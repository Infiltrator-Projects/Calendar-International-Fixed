#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
export LC_ALL=C
cd "$(dirname "$0")/.."
inputs=(Makefile SOURCE-MANIFEST.json docs/GUIDE.json docs/GUIDE.pdf)
for f in tests/*-cases.json;do inputs+=("$f" "$f.args");done
sha256sum "${inputs[@]}" >docs/RELEASE.sha256
sha256sum VERSION exports.map src/* i18n/* tests/*.cpp tests/*.hpp tools/* packaging/installer/* >docs/PROVIDER.sha256
