#!/bin/sh
set -eu

CASE=/home/kery-qi/yf/radare2/row-validation-output/case-012
INPUT="$CASE/inputs/dsc-page-size-zero.cache"

ASAN_OPTIONS=detect_leaks=0:abort_on_error=0 \
UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
"$CASE/build/harness_rebase_v2" "$INPUT"
