#!/usr/bin/env bash
set -eu

ROOT="/home/kery-qi/yf/gpac"
BIN="$ROOT/build/sanitizer/bin/gcc/gpac"
INPUT="$ROOT/row-validation-output/case-049/inputs/case049_symbol_sfstring_worldinfo.bt"

export UBSAN_OPTIONS="halt_on_error=0:abort_on_error=0:print_stacktrace=1"
exec "$BIN" -i "$INPUT" compositor:dur=0.2:fps=1 fout:dst=null
