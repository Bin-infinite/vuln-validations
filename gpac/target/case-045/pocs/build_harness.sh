#!/bin/sh
set -eu

repo=/home/kery-qi/yf/gpac
out=/home/kery-qi/yf/gpac/row-validation-output/case-045
libdir="$repo/build/sanitizer/bin/gcc"

clang -g -O0 -fsanitize=address,undefined \
  -DGPAC_HAVE_CONFIG_H -I"$repo/build/sanitizer" -I"$repo/include" \
  "$out/pocs/release_segment_null.c" \
  -L"$libdir" -Wl,-rpath,"$libdir" -lgpac \
  -o "$out/build/release_segment_null"
