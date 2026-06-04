#!/bin/sh
set -eu

OUT="/home/kery-qi/yf/gpac/row-validation-output/case-025"
BIN="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac"
INPUT="$OUT/inputs/empty-trun.mp4"

python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --out "$OUT" \
  --cwd "$OUT" \
  --timeout 20 \
  --enable-leaks \
  -- "$BIN" -i "$INPUT:gfreg=mp4dmx:sigfrag" inspect:log=null
