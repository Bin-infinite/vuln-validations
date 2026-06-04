#!/usr/bin/env bash
set -eu

repo="/home/kery-qi/yf/imagemagick"
case_out="/home/kery-qi/yf/imagemagick/row-validation-output/case-025"

python3 "$case_out/pocs/generate_yuv.py" >/dev/null
exec "$repo/build/utilities/magick" identify -ping -size 2x2 "yuv:$case_out/inputs/tiny_2x2.yuv[0]"
