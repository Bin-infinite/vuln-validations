#!/usr/bin/env bash
set -eu

ROOT="/home/kery-qi/yf/radare2"
OUT="$ROOT/row-validation-output/case-032"
BIN="$ROOT/build/binr/radare2/radare2"
INPUT="$OUT/inputs/probe.elf"

export ASAN_OPTIONS="abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=0"
export LSAN_OPTIONS="detect_leaks=0"

exec "$BIN" -q -e bin.dbginfo=true -e scr.color=0 -c q "$INPUT"
