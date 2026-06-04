#!/usr/bin/env bash
set -eu

CASE_DIR="$(cd "$(dirname "$0")/.." && pwd)"
RUN_DIR="$CASE_DIR/tmp/run-work"
FFMPEG="/home/kery-qi/yf/ffmpeg/build/ffmpeg"

rm -rf "$RUN_DIR"
mkdir -p "$RUN_DIR"
cp "$CASE_DIR/inputs/poc.m3u8" "$RUN_DIR/out.m3u8"

cd "$RUN_DIR"
"$FFMPEG" -hide_banner -nostdin -y \
  -f lavfi -i anullsrc=r=8000:cl=mono \
  -t 0.1 -c:a aac \
  -hls_flags append_list \
  -hls_time 1 \
  out.m3u8
