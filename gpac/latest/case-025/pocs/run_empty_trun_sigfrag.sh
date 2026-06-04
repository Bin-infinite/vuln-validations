#!/bin/sh
set -eu

OUT="/tmp/gpac-latest-recheck-20260604/cases/case-025"
BIN="/tmp/gpac-latest-wt/bin/gcc/gpac"
INPUT="$OUT/inputs/empty-trun.mp4"

python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --out "$OUT" \
  --cwd "$OUT" \
  --timeout 20 \
  --enable-leaks \
  -- "$BIN" -i "$INPUT:gfreg=mp4dmx:sigfrag" inspect:log=null
