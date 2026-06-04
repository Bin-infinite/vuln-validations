#!/usr/bin/env bash
set -euo pipefail

repo=/home/kery-qi/yf/imagemagick
out=/home/kery-qi/yf/imagemagick/row-validation-output/case-036

cd "$repo"
mkdir -p "$out/inputs"

./build/utilities/magick \
  -size 2048x2048 pattern:checkerboard \
  -colors 2 \
  "$out/inputs/palette-2048.gif"
