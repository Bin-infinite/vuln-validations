#!/bin/sh
set -eu

BIN="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac"
INPUT="/home/kery-qi/yf/gpac/row-validation-output/case-063/inputs/minimal.h263"

exec "$BIN" \
  -i "$INPUT" \
  rfh263:fps=30/1 \
  restamp:fps=-1/0 \
  inspect:log=null
