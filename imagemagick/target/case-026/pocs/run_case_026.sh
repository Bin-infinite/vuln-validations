#!/usr/bin/env bash
set -euo pipefail

OUT="/home/kery-qi/yf/imagemagick/row-validation-output/case-026"
REPO="/home/kery-qi/yf/imagemagick"
MAGICK="$REPO/build/utilities/magick"

rm -f "$OUT/tmp/poc_single.tiff"

UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1 \
LSAN_OPTIONS=detect_leaks=1 \
"$MAGICK" -size 1x1 xc:red -define tiff:write-layers=true "$OUT/tmp/poc_single.tiff"
