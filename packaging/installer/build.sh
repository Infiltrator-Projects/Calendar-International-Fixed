#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Native shell/GCC packaging for Infiltrator calendar modules. No Python is used.
set -euo pipefail
cd "$(dirname "$0")/../.."
root=$PWD
command=${1:-}; shift || :
profile=aggressive
output=dist
build_only=0
system_package_mode=0
jobs=$(nproc 2>/dev/null || printf 2); ((jobs>8)) && jobs=8
while (($#)); do
  case $1 in
    --profile) profile=${2:?missing profile};shift 2;;
    --output) output=${2:?missing output};shift 2;;
    --jobs) jobs=${2:?missing jobs};shift 2;;
    --build-only) build_only=1;shift;;
    --system-package-mode) system_package_mode=1;shift;;
    --help|-h) cat <<'HELP'
Infiltrator native calendar installer
  --profile aggressive|native|portable   CPU optimisation profile (default: aggressive)
  --build-only --output DIRECTORY        Build and validate without installing
  --system-package-mode                  Permit OS-owned root installation
HELP
      exit 0;;
    *) echo "Unknown installer option: $1" >&2;exit 2;;
  esac
done
case $profile in aggressive|native|portable);;*) echo "Invalid profile $profile" >&2;exit 2;;esac
[[ $jobs =~ ^[0-9]+$ && $jobs -gt 0 ]] || exit 2
case $command in release|deb|install);;*) echo 'Usage: build.sh release|deb|install [options]' >&2;exit 2;;esac
if [[ $command == install && $EUID -eq 0 && $system_package_mode != 1 && $build_only != 1 ]]; then
  echo 'Run as ordinary user unless using --system-package-mode' >&2;exit 2
fi
if [[ $command == install && $build_only == 1 && $output == dist ]]; then
  echo 'Build-only must specify --output DIRECTORY' >&2;exit 2
fi
. common/tools/temporal-metadata.sh
bash common/tools/check-temporal-inputs.sh
version=$(<VERSION)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || { echo 'Invalid version' >&2;exit 1; }
slug=${repository,,}
package="infiltrator-$slug"
resource="System/Resources/Calendars/$name.so"
guide="System/Resources/Documentation/$repository.pdf"
source_revision=$(bash packaging/installer/source-revision.sh)
# Only these tools are build-time requirements. The installed .so/PDF need none of them.
prereqs=(gcc g++ msgfmt make pkg-config dpkg dpkg-deb readelf strip tar sha256sum awk sed)
if [[ $command == release ]]; then prereqs+=(git); fi
missing=()
for bin in "${prereqs[@]}"; do command -v "$bin" >/dev/null || missing+=("$bin"); done
for pc in "${build_deps[@]}"; do
  if command -v pkg-config >/dev/null && ! pkg-config --exists "$pc"; then missing+=("$pc"); fi
done
if ((${#missing[@]})); then
  if [[ $command == install && $build_only == 0 ]]; then
    echo "Installing missing native build prerequisites: ${missing[*]}"
    apt=(apt-get -o DPkg::Lock::Timeout=300)
    if ((EUID!=0)); then apt=(sudo "${apt[@]}"); fi
    "${apt[@]}" update
    packages=(build-essential binutils pkg-config tar gzip git gettext locales)
    if requires glib-2.0; then packages+=(libglib2.0-dev); fi
    if requires icu-i18n; then packages+=(libicu-dev); fi
    "${apt[@]}" install -y --no-install-recommends "${packages[@]}"
  else
    printf 'Missing build prerequisites: %s\n' "${missing[*]}" >&2;exit 1
  fi
fi
for bin in "${prereqs[@]}"; do command -v "$bin" >/dev/null || { echo "Still missing $bin" >&2;exit 1; };done
for pc in "${build_deps[@]}"; do pkg-config --exists "$pc" || { echo "Still missing $pc" >&2;exit 1; };done
[[ -f common/VERSION ]] || { echo 'Missing pinned Common sources' >&2;exit 1; }
mkdir -p build
build_package() {
  local tune=$1 targetdir=$2 flags profileflags=() native=0
  local ver=$version
  [[ $tune == portable ]] || { ver="${ver}+native1"; native=1; }
  mkdir -p "$targetdir"
  targetdir=$(realpath "$targetdir")
  local machine
  machine=$(uname -m)
  flags='-g0 -pipe -flto -DNDEBUG -fPIC -std=c11 -O2'
  if [[ $tune == portable ]]; then
    [[ $machine == x86_64 ]] || { echo 'Portable package requires amd64' >&2;return 1; }
    flags+=' -march=x86-64 -mtune=generic'
  else
    flags='-g0 -pipe -flto -DNDEBUG -fPIC -std=c11 -O3'
    if [[ $machine == x86_64 ]]; then flags+=' -march=native -mtune=native'; else flags+=' -mcpu=native'; fi
  fi
  local pgo=disabled
  rm -rf build/package build/pgo
  mkdir -p build/package
  if [[ $tune == aggressive ]]; then
    pgo=trained-two-pass
    mkdir -p build/pgo
    CFLAGS="$flags -fprofile-generate=$root/build/pgo -fprofile-update=atomic" \
      LDFLAGS="-flto -fprofile-generate=$root/build/pgo -Wl,-z,relro,-z,now" \
      make --no-print-directory -j"$jobs" BUILD_DIR=build/package check
    build/provider-check "$(realpath "build/package/$name.so")" "$id" "$name" train
    find build/pgo -name '*.gcda' -print -quit | grep -q . || { echo 'PGO produced no measurements' >&2;return 1; }
    rm -rf build/package
    mkdir -p build/package
    CFLAGS="$flags -fprofile-use=$root/build/pgo -fprofile-correction -fprofile-partial-training" \
      LDFLAGS="-flto -fprofile-use=$root/build/pgo -Wl,-z,relro,-z,now" \
      make --no-print-directory -j"$jobs" BUILD_DIR=build/package check
  else
    CFLAGS="$flags" LDFLAGS='-flto -Wl,-z,relro,-z,now' \
      make --no-print-directory -j"$jobs" BUILD_DIR=build/package check
  fi
  local library="build/package/$name.so"
  strip --strip-unneeded "$library"
  bash common/calendar-tools/check.sh "$library"
  if readelf -Ws "$library" | grep -q __gcov; then echo 'PGO instrumented binary leaked' >&2;return 1;fi
  local stage=$(mktemp -d)
  mkdir -p "$stage/$(dirname "$resource")" "$stage/$(dirname "$guide")" "$stage/DEBIAN"
  install -m 0644 "$library" "$stage/$resource"
  bash common/tools/check-temporal-inputs.sh
  install -m 0644 docs/GUIDE.pdf "$stage/$guide"
  local libc_min
  libc_min=$(readelf --version-info "$library" | grep -oE 'GLIBC_[0-9]+(\.[0-9]+)+' | sed 's/^GLIBC_//' | sort -Vu | tail -1)
  libc_min=${libc_min:-2.34}
  local deps="libc6 (>= $libc_min)"
  if requires glib-2.0; then deps+=', libglib2.0-0 (>= 2.74) | libglib2.0-0t64 (>= 2.74)'; fi
  if requires icu-i18n; then
    deps+=', libicu72 | libicu73 | libicu74 | libicu75 | libicu76 | libicu77 | libicu78 | libicu79 | libicu80 | libicu81'
  fi
  local checksum arch
  checksum=$(sha256sum "$stage/$resource" | cut -d' ' -f1)
  arch=$(dpkg --print-architecture)
  cat > "$stage/DEBIAN/control" <<CONTROL
Package: $package
Version: $ver
Architecture: $arch
Section: libs
Priority: optional
Maintainer: Infiltrator Projects <noreply@infiltrator-projects.invalid>
Depends: $deps
Replaces: infiltrator-calendar-resources
Homepage: https://github.com/Infiltrator-Projects/$repository
X-Infiltrator-Source-Revision: $source_revision
X-Infiltrator-Native-Profile: $tune
X-Infiltrator-LTO: enabled
X-Infiltrator-PGO: $pgo
X-Infiltrator-Cflags: $flags
X-Infiltrator-Resource-SHA256: $checksum
Description: $name temporal calendar resource
 Native standalone calendar provider with passive illustrated PDF documentation.
CONTROL
  local destination="$targetdir/${package}_${ver}_${arch}.deb"
  dpkg-deb --root-owner-group -Zxz --build "$stage" "$destination"
  bash packaging/installer/check-package.sh "$destination" "$tune"
  rm -rf "$stage"
  echo "$destination"
}
case $command in
  deb)
    build_package "$profile" "$output";;
  install)
    if ((build_only)); then build_package "$profile" "$output"; exit; fi
    tmp=$(mktemp -d);trap 'rm -rf "$tmp"' EXIT
    build_package "$profile" "$tmp"
    found=("$tmp"/*.deb)
    if ((EUID==0));then dpkg --install "${found[0]}";else sudo -- dpkg --install "${found[0]}";fi;;
  release)
    mkdir -p "$output"
    output=$(realpath "$output")
    [[ -z $(find "$output" -mindepth 1 -maxdepth 1 -print -quit) ]] || { echo 'Release directory must be empty' >&2;exit 1; }
    build_package portable "$output"
    # Follow InfiltratorFS's exact-source network bootstrap contract.
    # Only commit identities and installation instructions enter the RUN.
    [[ "$repository" =~ ^Calendar-[A-Za-z0-9-]+$ ]] || exit 1
    [[ $(git rev-parse HEAD) == "$source_revision" ]] || exit 1
    common_revision=$(git ls-tree "$source_revision" -- common | awk '$1 == "160000" {print $3}')
    [[ "$common_revision" =~ ^[0-9a-f]{40}$ ]] || exit 1
    [[ $(git -C common rev-parse HEAD) == "$common_revision" ]] || exit 1
    prefix="${slug}-${version}"
    sed -e "s/@REPOSITORY@/$repository/g" -e "s/@VERSION@/$version/g" \
        -e "s/@SOURCE_COMMIT@/$source_revision/g" -e "s/@COMMON_COMMIT@/$common_revision/g" \
        packaging/installer/run-header.sh > "$output/${prefix}-native-installer.run"
    chmod 0755 "$output/${prefix}-native-installer.run"
    bash -n "$output/${prefix}-native-installer.run"
    [[ $(wc -c < "$output/${prefix}-native-installer.run") -lt 16384 ]] || exit 1
    [[ $(find "$output" -maxdepth 1 -type f | wc -l) == 2 ]] || { echo 'Expected exactly 2 uploaded release assets' >&2;exit 1; }
    printf 'Native, Python-free release generated: %s\n' "$prefix";;
esac
