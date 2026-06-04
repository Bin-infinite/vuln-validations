#!/usr/bin/env bash
set -eu

REPO=/home/kery-qi/yf/gnutls
OUT=/home/kery-qi/yf/gnutls/row-validation-output/case-005

mkdir -p "$OUT/build"

clang -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer \
  -I"$REPO/build/lib/includes" \
  -I"$REPO/lib/includes" \
  "$OUT/pocs/hash_fast_null_harness.c" \
  -L"$REPO/build/lib/.libs" -lgnutls \
  -Wl,-rpath,"$REPO/build/lib/.libs" \
  -o "$OUT/build/hash_fast_null_harness"
