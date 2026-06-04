#!/bin/sh
set -eu

OUT="/home/kery-qi/yf/gpac/row-validation-output/case-007"
BIN_DIR="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc"
GPAC="$BIN_DIR/gpac"
DRM="$OUT/inputs/vp9-cenc-drm.xml"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

exec "$GPAC" \
  "fin:src=null:pck=0x00000000:ptime=1/1000:#CodecID=vp9:#StreamType=Visual" \
  "cecrypt:cfile=$DRM" \
  -o null
