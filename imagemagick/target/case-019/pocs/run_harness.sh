#!/usr/bin/env bash
set -u

repo="/home/kery-qi/yf/imagemagick"
out="/home/kery-qi/yf/imagemagick/row-validation-output/case-019"
input="$out/inputs/paletted-256.png"
output="$out/tmp/harness-output.viff"

rm -f "$output"
export LD_LIBRARY_PATH="$repo/build/MagickCore/.libs:$repo/build/MagickWand/.libs:${LD_LIBRARY_PATH:-}"
export ASAN_OPTIONS="detect_leaks=1:halt_on_error=0:allocator_may_return_null=1:symbolize=1"
export LSAN_OPTIONS="detect_leaks=1"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1"

exec "$out/build/viff_leak_harness" "$input" "$output"
