#!/bin/sh
set -eu

CASE_DIR="/tmp/gpac-latest-recheck-20260604/cases/case-029"
REPO="/tmp/gpac-latest-wt"
BIN_DIR="$REPO/build/sanitizer/bin/gcc"

export LD_LIBRARY_PATH="$BIN_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export ASAN_OPTIONS="detect_leaks=1:halt_on_error=0:abort_on_error=0:allocator_may_return_null=1:symbolize=1"
export LSAN_OPTIONS="exitcode=23:report_objects=1:suppressions=$CASE_DIR/pocs/empty.lsan.supp"

"$CASE_DIR/build/oinf_oom_harness"
