#!/usr/bin/env bash
set -eu

REPO="${REPO:-/home/kery-qi/yf/ffmpeg}"
FFMPEG="${FFMPEG:-$REPO/build/ffmpeg}"

exec "$FFMPEG" \
  -hide_banner \
  -nostdin \
  -f lavfi \
  -i color=white:s=3x3:r=1:d=1 \
  -vf "format=gray,convolution=0m='2147483647 0 0 0 0 0 0 0 0'" \
  -frames:v 1 \
  -f null -
