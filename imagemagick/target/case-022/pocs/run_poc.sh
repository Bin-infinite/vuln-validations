#!/usr/bin/env bash
set -u

repo="/home/kery-qi/yf/imagemagick"
out="/home/kery-qi/yf/imagemagick/row-validation-output/case-022"
binary="$repo/build/utilities/magick"

export MAGICK_CONFIGURE_PATH="$out/inputs/policy-16m"
export ASAN_OPTIONS="detect_leaks=1:halt_on_error=0:abort_on_error=0:symbolize=1:allocator_may_return_null=1"
export LSAN_OPTIONS="detect_leaks=1"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=0:silence_unsigned_overflow=1"

rm -f "$out/tmp/poc-2800000x1.miff"
exec "$binary" -size 2800000x1 xc:red "MIFF:$out/tmp/poc-2800000x1.miff"
