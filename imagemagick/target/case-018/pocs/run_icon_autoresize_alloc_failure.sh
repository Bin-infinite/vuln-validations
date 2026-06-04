#!/usr/bin/env bash
set -euo pipefail

REPO=/home/kery-qi/yf/imagemagick
OUT=/home/kery-qi/yf/imagemagick/row-validation-output/case-018
MAGICK="$REPO/build/utilities/magick"
PRELOAD="$OUT/build/fail_acquire_magick_memory.so"
OUTPUT="$OUT/inputs/icon-autoresize-fail.ico"

rm -f "$OUTPUT"

export LD_PRELOAD="$PRELOAD"
export FAIL_ACQUIRE_MAGICK_MEMORY_CALL="${FAIL_ACQUIRE_MAGICK_MEMORY_CALL:-0}"
export ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1
export LSAN_OPTIONS=detect_leaks=1
export UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1

"$MAGICK" -size 256x256 xc:red -define icon:auto-resize=16,32 "$OUTPUT"
