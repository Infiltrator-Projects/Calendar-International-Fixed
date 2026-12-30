#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/../.."
package_file=$(realpath "${1:?Package required}")
profile=${2:?Profile required}
. common/tools/temporal-metadata.sh
expected="infiltrator-${repository,,}"
version=$(<VERSION)
[[ $profile == portable ]] || version+='+native1'
[[ $(dpkg-deb -f "$package_file" Package) == "$expected" ]] || exit 1
[[ $(dpkg-deb -f "$package_file" Version) == "$version" ]] || exit 1
# Expected published calendar source revision: verify actual DEB control
source_revision=$(bash packaging/installer/source-revision.sh)
[[ $(dpkg-deb -f "$package_file" X-Infiltrator-Source-Revision) == "$source_revision" ]] || { echo "Missing or mismatched calendar source revision in native package" >&2; exit 1; }
[[ $(dpkg-deb -f "$package_file" X-Infiltrator-Native-Profile) == "$profile" ]] || exit 1
[[ $(dpkg-deb -f "$package_file" X-Infiltrator-LTO) == enabled ]] || exit 1
if [[ $profile == aggressive ]]; then
  [[ $(dpkg-deb -f "$package_file" X-Infiltrator-PGO) == trained-two-pass ]] || exit 1
else
  [[ $(dpkg-deb -f "$package_file" X-Infiltrator-PGO) == disabled ]] || exit 1
fi
work=$(mktemp -d);trap 'rm -rf "$work"' EXIT
dpkg-deb --fsys-tarfile "$package_file" | tar --numeric-owner -tvf - | awk '$2 != "0/0" { bad=1 } END { exit (bad || !NR) }'
dpkg-deb --extract "$package_file" "$work"
mapfile -d '' -t files < <(find "$work" -type f -print0)
((${#files[@]}==2)) || { echo "Expected exactly two installed files; found ${#files[@]}" >&2;exit 1; }
lib="$work/System/Resources/Calendars/$name.so"
pdf="$work/System/Resources/Documentation/$repository.pdf"
[[ -f "$lib" && -f "$pdf" && ! -L "$lib" && ! -L "$pdf" ]] || exit 1
[[ -z $(find "$work/System/Resources/Documentation" -mindepth 1 -type d -print -quit) ]] || { echo "Documentation must contain files directly, without component folders" >&2; exit 1; }
[[ $(head -c 5 "$pdf") == '%PDF-' ]] || exit 1
cmp docs/GUIDE.pdf "$pdf"
[[ $(stat -c '%a' "$lib") == 644 && $(stat -c '%a' "$pdf") == 644 ]] || exit 1
[[ $(sha256sum "$lib" | cut -d' ' -f1) == "$(dpkg-deb -f "$package_file" X-Infiltrator-Resource-SHA256)" ]] || exit 1
[[ -z $(dpkg-deb -f "$package_file" Depends) && -z $(dpkg-deb -f "$package_file" Pre-Depends) ]]
[[ $(dpkg-deb -f "$package_file" X-Infiltrator-Common-Revision) == "$(awk '$1=="COMMON_REVISION" {print $3}' Makefile)" ]]
[[ $(dpkg-deb -f "$package_file" Replaces) == infiltrator-calendar-resources ]]
[[ $(dpkg-deb -f "$package_file" Architecture) == "$(dpkg --print-architecture)" ]]
[[ -z $(find "$work" ! -type f ! -type d -print -quit) ]]
dpkg-deb -e "$package_file" "$work/control"
[[ $(find "$work/control" -mindepth 1 -printf '%P\n') == control ]]
make -s --no-print-directory PROFILE="$profile" BUILD_DIR="build/$profile" "build/$profile/contract"
bash tools/verify.sh "$lib" "build/$profile/contract"
echo "$expected checked the installed C++20 module and its manual"
