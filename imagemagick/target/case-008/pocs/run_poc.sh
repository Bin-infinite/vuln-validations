#!/usr/bin/env bash
set -euo pipefail

case_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
repo="/home/kery-qi/yf/imagemagick"
input="$case_dir/inputs/xcf-load-level-offset-overflow.xcf"

python3 "$case_dir/pocs/generate_xcf_overflow.py" "$input"
cd "$repo"
exec ./build/utilities/magick identify "$input"
