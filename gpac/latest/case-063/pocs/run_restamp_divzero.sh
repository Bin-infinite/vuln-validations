#!/bin/sh
set -eu

BIN="/tmp/gpac-latest-wt/bin/gcc/gpac"
INPUT="/tmp/gpac-latest-recheck-20260604/cases/case-063/inputs/minimal.h263"

exec "$BIN" \
  -i "$INPUT" \
  rfh263:fps=30/1 \
  restamp:fps=-1/0 \
  inspect:log=null
