#!/bin/sh
set -eu

repo=/tmp/gpac-latest-wt
out=/tmp/gpac-latest-recheck-20260604/cases/case-045
libdir="$repo/build/sanitizer/bin/gcc"

clang -g -O0 -fsanitize=address,undefined \
  -DGPAC_HAVE_CONFIG_H -I"$repo/build/sanitizer" -I"$repo/include" \
  "$out/pocs/release_segment_null.c" \
  -L"$libdir" -Wl,-rpath,"$libdir" -lgpac \
  -o "$out/build/release_segment_null"
