#!/usr/bin/env bash
set -euo pipefail

repo=/home/kery-qi/yf/imagemagick
out=/home/kery-qi/yf/imagemagick/row-validation-output/case-036
input="$out/inputs/palette-2048.gif"

cd "$repo"

exec env \
  UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
  ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1 \
  LSAN_OPTIONS=detect_leaks=1 \
  ./build/utilities/magick \
    "$input" \
    -set colorspace Log \
    -limit memory 1MiB \
    -limit map 1MiB \
    -limit disk 0 \
    -colorspace sRGB \
    "$out/tmp/out-setlog-2048-script.png"
