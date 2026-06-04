#!/usr/bin/env bash
set -u

REPO=/home/kery-qi/yf/imagemagick
INPUT=/home/kery-qi/yf/imagemagick/row-validation-output/case-033/inputs/one-white.ppm
MAGICK="$REPO/build/utilities/magick"

ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1 \
LSAN_OPTIONS=detect_leaks=1:exitcode=23 \
UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
"$MAGICK" "$INPUT" -limit width 0 -hough-lines 9x9+1 null:
