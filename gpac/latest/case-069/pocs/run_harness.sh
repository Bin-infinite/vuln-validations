#!/bin/sh
set -eu

OUT_DIR=/tmp/gpac-latest-recheck-20260604/cases/case-069
REPO=/tmp/gpac-latest-wt

clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined \
  -DGPAC_HAVE_CONFIG_H \
  -I"$REPO/build/sanitizer" \
  -I"$REPO/include" \
  "$OUT_DIR/pocs/mhasmx_overflow_harness.c" \
  "$REPO/build/sanitizer/src/filters/rewrite_mhas.o" \
  -L"$REPO/build/sanitizer/bin/gcc" \
  -lgpac \
  -Wl,-rpath,"$REPO/build/sanitizer/bin/gcc" \
  -o "$OUT_DIR/build/mhasmx_overflow_harness"

"$OUT_DIR/build/mhasmx_overflow_harness"
