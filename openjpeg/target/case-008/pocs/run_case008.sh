#!/usr/bin/env bash
set -eu

CASE_DIR="/home/kery-qi/yf/openjpeg/row-validation-output/case-008"
BIN="/home/kery-qi/yf/openjpeg/build/bin/opj_decompress"
INPUT="$CASE_DIR/inputs/case008_tile_overflow.j2k"
OUT="$CASE_DIR/tmp/case008_tile_overflow.pgx"

UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1" \
"$BIN" -i "$INPUT" -o "$OUT" -t 1 -quiet
