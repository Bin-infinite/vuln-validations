#!/usr/bin/env bash
set -euo pipefail

case_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
variant="${1:-stress}"
input="$case_dir/inputs/case030-${variant}.mp4"

python3 "$case_dir/pocs/make_mov_case030.py" "$input" "$variant"

args=(-v trace -show_entries format=duration,bit_rate -of default=nw=1:nk=1)
if [[ "$variant" == "elst-overflow" ]]; then
    args=(-advanced_editlist 0 "${args[@]}")
fi

exec /home/kery-qi/yf/ffmpeg/build/ffprobe "${args[@]}" "$input"
