#!/usr/bin/env bash
set -euo pipefail

REPO=/home/kery-qi/yf/ffmpeg
OUT=/home/kery-qi/yf/ffmpeg/row-validation-output/case-029
HARNESS="$OUT/build/g723_parser_overflow_harness"

clang -std=c17 -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined \
  -I"$REPO" -I"$REPO/build" \
  "$OUT/pocs/g723_parser_overflow_harness.c" \
  "$REPO/build/libavcodec/g723_1_parser.o" \
  -o "$HARNESS"

"$HARNESS" "$OUT/inputs/g723_mode0.bin"
