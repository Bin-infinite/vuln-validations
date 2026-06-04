#!/usr/bin/env bash
set -eu

MODE="${1:-null-colour-type}"
exec /tmp/gpac-latest-recheck-20260604/cases/case-065/build/color_info_null_harness "$MODE"
