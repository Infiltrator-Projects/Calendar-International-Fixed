#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
export LC_ALL=C
so=$(realpath "${1:?Module required}")
contract=$(realpath "${2:?Contract executable required}")
cd "$(dirname "$0")/.."
bash common/tools/check-temporal-inputs.sh
sha256sum --quiet -c docs/PROVIDER.sha256
dynamic=$(readelf -dW "$so")
[[ $dynamic == *"Dynamic section"* && $dynamic != *"(NEEDED)"* &&
   $dynamic != *"(INIT"* && $dynamic != *"(FINI"* ]]
imports=$(nm -D --undefined-only "$so"|awk '{print $1,$2}')
if grep -Evx 'w (getenv|nl_langinfo)|^$' <<<"$imports"; then exit 1; fi
exports=$(nm -D --defined-only "$so" | awk '{print $2,$3}' | sort)
[[ $exports == 'T infiltratr_temporal_calendar_provider_v1
T infiltratr_temporal_resource_metadata_v1' ]]
symbols=$(readelf -Ws "$so")
[[ $symbols != *'__gcov'* ]]
"$contract" "$so"
bash common/calendar-tools/check.sh "$so"
