#!/usr/bin/env bash
set -eu

RADARE2_BIN="${RADARE2_BIN:-/home/kery-qi/yf/radare2/build/binr/radare2/radare2}"
INPUT_FILE="${INPUT_FILE:-/home/kery-qi/yf/radare2/row-validation-output/case-008/inputs/onebyte.bin}"

export UBSAN_OPTIONS="print_stacktrace=1:halt_on_error=0"
export ASAN_OPTIONS="abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1"
export LSAN_OPTIONS="detect_leaks=0"

exec "$RADARE2_BIN" -q -N -n -e scr.color=false -c "aos 268435456" -c "q" "$INPUT_FILE"
