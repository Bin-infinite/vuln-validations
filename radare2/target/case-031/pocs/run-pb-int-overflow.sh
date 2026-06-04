#!/usr/bin/env bash
set -u
ROOT=/home/kery-qi/yf/radare2
BIN="$ROOT/build/binr/radare2/radare2"
export ASAN_OPTIONS="abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1"
export LSAN_OPTIONS="detect_leaks=0"
exec "$BIN" -q -n -N -e scr.color=0 -e scr.interactive=false -i /home/kery-qi/yf/radare2/row-validation-output/case-031/inputs/pb-int-overflow.r2 malloc://1
