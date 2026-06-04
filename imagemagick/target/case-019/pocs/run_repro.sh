#!/usr/bin/env bash
set -u

repo="/home/kery-qi/yf/imagemagick"
out="/home/kery-qi/yf/imagemagick/row-validation-output/case-019"
input="$out/inputs/paletted-256.png"
output="$out/tmp/repro.viff"

rm -f "$output"
export MAGICK_CONFIGURE_PATH="$out/pocs"
export ASAN_OPTIONS="detect_leaks=1:halt_on_error=0:allocator_may_return_null=1:symbolize=1"
export LSAN_OPTIONS="detect_leaks=1"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1"

exec "$repo/build/utilities/magick" "$input" "VIFF:$output"
