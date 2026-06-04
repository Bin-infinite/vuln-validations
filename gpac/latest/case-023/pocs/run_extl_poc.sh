#!/usr/bin/env bash
set -eu

case_dir="$(cd "$(dirname "$0")/.." && pwd)"
repo="/home/kery-qi/yf/gpac"
bin_dir="$repo/build/sanitizer/bin/gcc"
input="$case_dir/inputs/extl_name_size_wrap.mp4"

export LD_LIBRARY_PATH="$bin_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$bin_dir/MP4Box" -info "$input"
