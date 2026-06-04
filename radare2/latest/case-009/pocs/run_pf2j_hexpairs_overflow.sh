#!/bin/sh
set -eu
UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1 exec /home/kery-qi/yf/radare2/build/binr/radare2/radare2 -q -N -e scr.color=0 -c "pf2j b[2147483647]X" -c q malloc://16
