#!/usr/bin/env bash
set -eu

ROOT="/home/kery-qi/yf/gpac"
OUT="$ROOT/row-validation-output/case-049"
SRC="$OUT/pocs/case049_load_bt_harness.c"
DIRECT_SRC="$OUT/pocs/case049_direct_sfstring_harness.c"
BIN="$OUT/build/case049_direct_sfstring_harness"
LIBDIR="$ROOT/build/sanitizer/bin/gcc"

export UBSAN_OPTIONS="halt_on_error=0:abort_on_error=0:print_stacktrace=1:exitcode=0"

clang \
  -I"$ROOT/include" \
  -I"$ROOT" \
  -I"$ROOT/build/sanitizer" \
  -DGPAC_HAVE_CONFIG_H \
  -g -O1 -fno-omit-frame-pointer \
  -fsanitize=address,undefined \
  "$DIRECT_SRC" \
  "$LIBDIR/libgpac_static.a" \
  -lm -lGL -lGLU -lX11 -lz -lssl -lcrypto -ljpeg -lpng16 -lpthread -llzma -ldl \
  -o "$BIN"

exec "$BIN"
