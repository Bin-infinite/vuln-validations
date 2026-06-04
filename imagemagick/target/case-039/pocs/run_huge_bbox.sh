#!/usr/bin/env bash
set -eu
CASE_OUT="/home/kery-qi/yf/imagemagick/row-validation-output/case-039"
MAGICK="/home/kery-qi/yf/imagemagick/build/utilities/magick"
exec "$MAGICK" identify "$CASE_OUT/inputs/huge-bbox.eps"
