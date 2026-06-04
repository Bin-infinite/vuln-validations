#!/usr/bin/env bash
set -eu

CASE_DIR="/home/kery-qi/yf/gpac/row-validation-output/case-061"
BIN_DIR="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export LD_PRELOAD="$CASE_DIR/build/fail_gf_list_new_malloc.so"

exec "$CASE_DIR/build/strokedasharray_harness"
