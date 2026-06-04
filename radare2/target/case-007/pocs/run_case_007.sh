#!/usr/bin/env bash
set -eu

REPO="/home/kery-qi/yf/radare2"
BIN="$REPO/build/binr/radare2/radare2"
INPUT="$REPO/row-validation-output/case-007/inputs/x86_mov_rip.bin"

cd "$REPO"
ASAN_OPTIONS=detect_leaks=0 \
UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
"$BIN" -q -n \
  -e scr.color=0 \
  -e asm.arch=x86 \
  -e asm.bits=64 \
  -c aobj \
  -c q \
  "$INPUT"
