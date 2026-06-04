#!/usr/bin/env bash
set -eu

ROOT="/home/kery-qi/yf/gpac"
OUT="/home/kery-qi/yf/gpac/row-validation-output/case-042"
BIN="$ROOT/build/sanitizer/bin/gcc/gpac"
export LD_LIBRARY_PATH="$ROOT/build/sanitizer/bin/gcc${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

rm -f "$OUT/runs/tiny.gsf"
exec "$BIN" -noprog -no-probe \
  "fin:src=$OUT/inputs/tiny.bin:block_size=4:ext=bin" \
  "gsfmx:ext=bin:mpck=0" \
  -o "$OUT/runs/tiny.gsf"
