#!/bin/sh
set -eu

CASE_DIR="/home/kery-qi/yf/gpac/row-validation-output/case-029"
REPO="/home/kery-qi/yf/gpac"
BIN_DIR="$REPO/build/sanitizer/bin/gcc"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export ASAN_OPTIONS="detect_leaks=1:halt_on_error=0:abort_on_error=0:allocator_may_return_null=1:symbolize=1"
export LSAN_OPTIONS="exitcode=23:report_objects=1:suppressions=$CASE_DIR/pocs/empty.lsan.supp"

"$CASE_DIR/build/oinf_oom_harness"
