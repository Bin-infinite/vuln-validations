#!/bin/sh
set -eu

CASE_DIR=/home/kery-qi/yf/gpac/row-validation-output/case-043
BIN_DIR=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
INPUT="$CASE_DIR/inputs/short_header.amr"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$BIN_DIR/gpac" "fin:src=null:pck=str@#!AM:#StreamType=0xE1:#Extension=amr" rfamr inspect:mode=pck
