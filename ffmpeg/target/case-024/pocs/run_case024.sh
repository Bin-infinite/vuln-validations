#!/usr/bin/env bash
set -eu

case_dir="$(cd "$(dirname "$0")/.." && pwd)"
repo="/home/kery-qi/yf/ffmpeg"
out_file="${case_dir}/artifacts/case024-mismatch.iamf"

rm -f "$out_file"

"${repo}/build/ffmpeg" \
  -hide_banner -nostdin -y \
  -f lavfi -i anullsrc=channel_layout=stereo:sample_rate=48000 \
  -t 0.01 \
  -map 0:a \
  -c:a flac \
  -stream_group "$(cat "${case_dir}/inputs/audio_element_stereo.txt")" \
  -stream_group "$(cat "${case_dir}/inputs/mix_presentation_mismatched_annotations.txt")" \
  -f iamf "$out_file"
