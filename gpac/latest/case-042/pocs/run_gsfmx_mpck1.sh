#!/usr/bin/env bash
set -eu

ROOT="/tmp/gpac-latest-wt"
OUT="/tmp/gpac-latest-recheck-20260604/cases/case-042"
BIN="$ROOT/build/sanitizer/bin/gcc/gpac"
export LD_LIBRARY_PATH="$ROOT/build/sanitizer/bin/gcc${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

rm -f "$OUT/runs/tiny-mpck1.gsf"
exec "$BIN" -noprog -no-probe \
  "fin:src=$OUT/inputs/tiny.bin:block_size=4:ext=bin" \
  "gsfmx:ext=bin:mpck=1" \
  -o "$OUT/runs/tiny-mpck1.gsf"
