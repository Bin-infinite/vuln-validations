#!/usr/bin/env bash
set -eu

case_out="/tmp/gpac-latest-recheck-20260604/cases/case-052"
repo="/tmp/gpac-latest-wt"
bin_dir="$repo/build/sanitizer/bin/gcc"
harness="$case_out/build/gf_bs_write_data_overflow"

mkdir -p "$case_out/build"
clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined \
  -DGPAC_HAVE_CONFIG_H \
  -I"$repo/include" -I"$repo/build/sanitizer" \
  "$case_out/pocs/gf_bs_write_data_overflow.c" \
  -L"$bin_dir" -lgpac -Wl,-rpath,"$bin_dir" \
  -o "$harness"

LD_LIBRARY_PATH="$bin_dir${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" "$harness"
