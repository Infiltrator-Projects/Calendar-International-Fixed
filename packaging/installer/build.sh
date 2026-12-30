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
common_revision=$(awk '$1=="COMMON_REVISION" {print $3}' Makefile)
if [[ -d .git || -f .git ]]; then
  [[ $(git rev-parse HEAD) == "$source_revision" && $(git rev-parse HEAD:common) == "$common_revision" ]]
  git diff --quiet HEAD --ignore-submodules=none
fi
prereqs=(g++ make dpkg dpkg-deb readelf nm strip sha256sum awk base64 sed)
missing=()
for bin in "${prereqs[@]}";do command -v "$bin" >/dev/null || missing+=("$bin");done
if ((${#missing[@]})); then
  if [[ $command != install || $build_only == 1 ]];then
    printf 'Missing compiler or package tool  %s\n' "${missing[@]}" >&2;exit 1
  fi
  apt=(apt-get -o DPkg::Lock::Timeout=300)
  if ((EUID!=0));then apt=(sudo "${apt[@]}");fi
  "${apt[@]}" update
  "${apt[@]}" install -y --no-install-recommends build-essential binutils
fi
if [[ -n ${SOURCE_DATE_EPOCH:-} ]];then export SOURCE_DATE_EPOCH
elif [[ -f SOURCE-EPOCH ]];then export SOURCE_DATE_EPOCH=$(<SOURCE-EPOCH)
else SOURCE_DATE_EPOCH=$(git show -s --format=%ct HEAD);export SOURCE_DATE_EPOCH;fi
build_package() (
  set -euo pipefail
  local tune=$1 targetdir=$2 ver=$version flags pgo=disabled
  if [[ $tune == portable ]];then
    [[ $(dpkg --print-architecture) == amd64 ]] || { echo 'Portable build requires amd64' >&2;exit 1; }
  else ver+=+native1;fi
  if [[ $tune == aggressive ]];then pgo=trained-two-pass;fi
  local path="build/$tune"
  make --no-print-directory -j"$jobs" PROFILE="$tune" BUILD_DIR="$path" all "$path/contract"
  flags=$(<"$path/.compile-options")
  mkdir -p "$targetdir"
  targetdir=$(realpath "$targetdir")
  work=$(mktemp -d)
  trap 'rm -rf -- "$work"' EXIT
  local stage="$work/stage"
  mkdir -p "$stage/DEBIAN"
  install -Dm644 "$path/$name.so" "$stage/$resource"
  strip --strip-unneeded "$stage/$resource"
  install -Dm644 docs/GUIDE.pdf "$stage/$guide"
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
Replaces: infiltrator-calendar-resources
Homepage: https://github.com/Infiltrator-Projects/$repository
X-Infiltrator-Source-Revision: $source_revision
X-Infiltrator-Common-Revision: $common_revision
X-Infiltrator-Native-Profile: $tune
X-Infiltrator-LTO: enabled
X-Infiltrator-PGO: $pgo
X-Infiltrator-Cflags: $flags
X-Infiltrator-Resource-SHA256: $checksum
Description: $name temporal calendar resource
 Native standalone calendar provider with passive illustrated PDF documentation.
CONTROL
  local filename="${package}_${ver}_${arch}.deb"
  dpkg-deb --root-owner-group -Zxz --build "$stage" "$work/$filename"
  bash packaging/installer/check-package.sh "$work/$filename" "$tune"
  mv "$work/$filename" "$targetdir/"
  echo "$targetdir/$filename"
)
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
    [[ "$common_revision" =~ ^[0-9a-f]{40}$ ]]
    sha256sum --quiet -c tools/headers.sha256 || exit 1
    if [[ -e common/.git ]]; then [[ $(git -C common rev-parse HEAD) == "$common_revision" ]]; fi || exit 1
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
