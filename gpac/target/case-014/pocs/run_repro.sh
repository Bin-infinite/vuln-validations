#!/bin/sh
set -eu

BIN_DIR="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc"
GPAC="$BIN_DIR/gpac"
INPUT_DIR="/home/kery-qi/yf/gpac/row-validation-output/case-014/inputs"

if [ "${1:-}" = "null-packet" ]; then
	"$GPAC" -no-probe 'fin:src=null:pck=1@(nil):#Extension=amr:#StreamType=225' rfamr inspect:full:log=null -stats
	exit $?
fi

"$GPAC" -no-probe -i "$INPUT_DIR/${1:-one_incomplete_frame.amr}:ext=amr" rfamr inspect:full:log=null -stats
