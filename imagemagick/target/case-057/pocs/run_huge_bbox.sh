#!/bin/sh
set -eu

REPO="/home/kery-qi/yf/imagemagick"
POC="$REPO/row-validation-output/case-057/inputs/huge-bbox.ps"

UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1" \
ASAN_OPTIONS="abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1" \
"$REPO/build/utilities/magick" identify "$POC"
