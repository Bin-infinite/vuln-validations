#!/usr/bin/env bash
set -eu

FFMPEG_BIN="${FFMPEG_BIN:-/home/kery-qi/yf/ffmpeg/build/ffmpeg}"

exec "$FFMPEG_BIN" \
  -hide_banner \
  -v error \
  -filter_complex_threads 2048 \
  -f lavfi \
  -i "nullsrc=s=1x2000000:r=1,format=gray" \
  -filter_complex "[0:v]estdif=mode=frame[out]" \
  -map "[out]" \
  -frames:v 2 \
  -f null -
