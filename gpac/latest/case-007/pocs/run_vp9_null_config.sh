#!/bin/sh
set -eu

OUT="/tmp/gpac-latest-recheck-20260604/cases/case-007"
BIN_DIR="/tmp/gpac-latest-wt/bin/gcc"
GPAC="$BIN_DIR/gpac"
DRM="$OUT/inputs/vp9-cenc-drm.xml"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

exec "$GPAC" \
  "fin:src=null:pck=0x00000000:ptime=1/1000:#CodecID=vp9:#StreamType=Visual" \
  "cecrypt:cfile=$DRM" \
  -o null
