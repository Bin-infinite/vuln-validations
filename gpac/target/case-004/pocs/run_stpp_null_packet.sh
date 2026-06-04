#!/usr/bin/env bash
set -eu

OUT_DIR="/home/kery-qi/yf/gpac/row-validation-output/case-004"
BIN_DIR="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc"
OUTPUT_NHML="$OUT_DIR/inputs/stpp-null-packet.nhml"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

exec "$BIN_DIR/gpac" \
  "fin:src=null:pck=10@0:ptime=1/1000:#CodecID=stpp:#StreamType=text" \
  "nhmlw:nhmlonly" \
  -o "$OUTPUT_NHML"
