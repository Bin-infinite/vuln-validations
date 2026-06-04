#!/usr/bin/env bash
set -euo pipefail

case_out="/tmp/gpac-latest-recheck-20260604/cases/case-017"
repo="/tmp/gpac-latest-wt"
build="/tmp/gpac-latest-wt"
bin="$build/bin/gcc"
harness_src="$case_out/pocs/getesd_null_out_harness.c"
harness_bin="$case_out/build/getesd_null_out_harness"

clang \
  -I"$repo/include" \
  -I"$build" \
  -DGPAC_HAVE_CONFIG_H \
  -g -O1 -fno-omit-frame-pointer \
  -fsanitize=address,undefined -fno-sanitize-recover \
  "$harness_src" \
  -L"$bin" -Wl,-rpath,"$bin" \
  -lgpac_static \
  -lm -lGL -lGLU -lX11 -lz -lssl -lcrypto -ljpeg -lpng16 -lpthread -llzma -ldl -lrt \
  -o "$harness_bin"

"$harness_bin"
