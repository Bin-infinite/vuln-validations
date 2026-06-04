#!/usr/bin/env bash
set -euo pipefail

REPO=/home/kery-qi/yf/imagemagick
OUT=/home/kery-qi/yf/imagemagick/row-validation-output/case-017
MAGICK_CONFIGURE_PATH="$OUT/inputs"
export MAGICK_CONFIGURE_PATH

"$REPO/build/utilities/magick" -size 6000000x1 xc:red "$OUT/tmp/poc-wide-row.miff"
