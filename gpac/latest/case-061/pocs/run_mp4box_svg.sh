#!/usr/bin/env bash
set -eu

CASE_DIR="/tmp/gpac-latest-recheck-20260604/cases/case-061"
BIN_DIR="/tmp/gpac-latest-wt/bin/gcc"
OUT_MP4="$CASE_DIR/tmp/strokedasharray.mp4"

rm -f "$OUT_MP4"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1"
exec "$BIN_DIR/MP4Box" -quiet -add "$CASE_DIR/inputs/strokedasharray.svg" -new "$OUT_MP4"
