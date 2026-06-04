#!/bin/sh
set -eu

OUT="/tmp/gpac-latest-recheck-20260604/cases/case-028"
BIN_DIR="/tmp/gpac-latest-wt/bin/gcc"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
ASAN_LIB="$(cc -print-file-name=libasan.so)"
export LD_PRELOAD="$ASAN_LIB:$OUT/build/fail_gf_malloc.so${LD_PRELOAD:+:$LD_PRELOAD}"
export GPAC_FAIL_CALLER_OFFSET=0x10f6fff

exec "$OUT/build/media_odf_harness" \
	"$OUT/inputs/media_odf_poc.mp4" \
	"$OUT/inputs/od_update_au.bin"
