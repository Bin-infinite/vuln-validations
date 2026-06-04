#!/usr/bin/env bash
set -eu

MODE="${1:-null-colour-type}"
exec /home/kery-qi/yf/gpac/row-validation-output/case-065/build/color_info_null_harness "$MODE"
