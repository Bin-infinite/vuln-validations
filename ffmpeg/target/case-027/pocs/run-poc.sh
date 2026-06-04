#!/bin/sh
set -eu

REPO=/home/kery-qi/yf/ffmpeg
FFMPEG="$REPO/build/ffmpeg"

exec "$FFMPEG" \
  -nostdin -hide_banner -v error \
  -f lavfi -i "color=white:s=3x3:r=1:d=1" \
  -vf "format=gray,convolution=0m='2147483647 0 0 0 0 0 0 0 0'" \
  -frames:v 1 -f null -
