#!/bin/sh
set -eu

OUT_DIR=/home/kery-qi/yf/gpac/row-validation-output/case-069
REPO=/home/kery-qi/yf/gpac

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
