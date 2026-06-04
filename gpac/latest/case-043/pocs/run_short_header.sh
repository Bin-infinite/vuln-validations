#!/bin/sh
set -eu

CASE_DIR=/tmp/gpac-latest-recheck-20260604/cases/case-043
BIN_DIR=/tmp/gpac-latest-wt/bin/gcc
INPUT="$CASE_DIR/inputs/short_header.amr"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$BIN_DIR/gpac" "fin:src=null:pck=str@#!AM:#StreamType=0xE1:#Extension=amr" rfamr inspect:mode=pck
