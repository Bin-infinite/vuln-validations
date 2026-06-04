#!/bin/sh
set -eu

repo=${REPO:-/home/kery-qi/yf/imagemagick}
out=${OUT:-/home/kery-qi/yf/imagemagick/row-validation-output/case-015/tmp/poc-script.tiff}

cd "$repo"
exec env UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
  ./build/utilities/magick \
  -size 1x1 xc:white \
  -define tiff:tile-geometry=1000000000x1000000000 \
  "$out"
