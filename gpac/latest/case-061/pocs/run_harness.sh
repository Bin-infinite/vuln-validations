#!/usr/bin/env bash
set -eu

CASE_DIR="/tmp/gpac-latest-recheck-20260604/cases/case-061"
BIN_DIR="/tmp/gpac-latest-wt/bin/gcc"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export LD_PRELOAD="$CASE_DIR/build/fail_gf_list_new_malloc.so"

exec "$CASE_DIR/build/strokedasharray_harness"
