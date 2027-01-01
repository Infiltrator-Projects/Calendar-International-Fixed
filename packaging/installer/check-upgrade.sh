#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/../.."
package_file=$(realpath "${1:?Package required}")
. tools/metadata.sh
package="${repository,,}"
resource="System/Libraries/Calendars/$installed_name.so"
work=$(mktemp -d);trap 'rm -rf "$work"' EXIT
mkdir -p "$work/legacy/DEBIAN" "$work/legacy/$(dirname "$resource")"
cat > "$work/legacy/DEBIAN/control" <<CONTROL
Package: infiltrator-calendar-resources
Version: 1.19.78
Architecture: $(dpkg --print-architecture)
Maintainer: Infiltrator Projects <noreply@infiltrator-projects.invalid>
Description: isolated legacy ownership fixture
CONTROL
printf 'legacy module' > "$work/legacy/$resource"
printf 'unrelated module' > "$work/legacy/System/Libraries/Calendars/Other Provider.so"
dpkg-deb --root-owner-group --build "$work/legacy" "$work/legacy.deb"
. tools/isolated-root.sh
prepare_test_root "$work/system" "$resource" "System/Resources/Manuals/Calendars/$installed_name.pdf" "System/Libraries/Calendars/Other Provider.so"
dpkg=(dpkg --force-not-root --log="$work/dpkg.log" --root "$work/system")
"${dpkg[@]}" --unpack "$work/legacy.deb"
"${dpkg[@]}" --unpack "$package_file"
owner=$(dpkg-query --admindir "$work/system/var/lib/dpkg" --search "/$resource")
[[ $owner == "$package: /$resource" ]] || { echo "Ownership transfer failed: $owner" >&2; exit 1; }
[[ $(head -c 4 "$work/system/$resource" | od -An -tx1 | tr -d ' \n') == 7f454c46 ]] || exit 1
[[ -f "$work/system/System/Libraries/Calendars/Other Provider.so" ]] || exit 1
"${dpkg[@]}" --remove "$package"
[[ ! -e "$work/system/$resource" && -e "$work/system/System/Libraries/Calendars/Other Provider.so" ]] || exit 1
"${dpkg[@]}" --unpack "$package_file"
"${dpkg[@]}" --remove infiltrator-calendar-resources
[[ -e "$work/system/$resource" && ! -e "$work/system/System/Libraries/Calendars/Other Provider.so" ]] || exit 1
echo "$package: legacy ownership transfer and independent removal passed"

# Upgrade the same independent package from its former module and manual locations.
# A real dpkg transaction must retire both package-owned files while
# preserving unrelated documentation already present at the shared root.
layout="$work/layout-legacy"
legacy_guide="System/Resources/Documentation/$repository.pdf"
legacy_module="System/Resources/Calendars/$name.so"
guide="System/Resources/Manuals/Calendars/$installed_name.pdf"
mkdir -p "$layout/DEBIAN" "$layout/$(dirname "$legacy_module")" "$layout/$(dirname "$legacy_guide")"
cat > "$layout/DEBIAN/control" <<CONTROL
Package: $package
Version: 0.0.0
Architecture: $(dpkg --print-architecture)
Maintainer: Infiltrator Projects <noreply@infiltrator-projects.invalid>
Description: isolated old documentation layout fixture
CONTROL
printf 'old module' > "$layout/$legacy_module"
printf '%%PDF-1.4 old manual' > "$layout/$legacy_guide"
dpkg-deb --root-owner-group --build "$layout" "$work/layout-legacy.deb"
prepare_test_root "$work/layout-system" "$resource" "$guide" "$legacy_guide" "$legacy_module" "System/Resources/Documentation/" "System/Resources/Calendars/"
dpkg --force-not-root --log="$work/dpkg.log" --root "$work/layout-system" --unpack "$work/layout-legacy.deb"
printf 'unrelated personal document' > "$work/layout-system/System/Resources/Documentation/Personal.pdf"
dpkg --force-not-root --log="$work/dpkg.log" --root "$work/layout-system" --unpack "$package_file"
[[ -f "$work/layout-system/$guide" && ! -e "$work/layout-system/$legacy_guide" && ! -e "$work/layout-system/$legacy_module" && -f "$work/layout-system/$resource" ]] || exit 1
[[ $(cat "$work/layout-system/System/Resources/Documentation/Personal.pdf") == 'unrelated personal document' ]] || exit 1
owner=$(dpkg-query --admindir "$work/layout-system/var/lib/dpkg" --search "/$guide")
[[ $owner == "$package: /$guide" ]] || exit 1
echo "$package: manual and library ownership and old folder removal passed"
