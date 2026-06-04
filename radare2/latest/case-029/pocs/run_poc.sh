#!/bin/sh
set -eu

ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=0 \
UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
/home/kery-qi/yf/radare2/row-validation-output/case-029/build/r_str_word_get0set_overflow
