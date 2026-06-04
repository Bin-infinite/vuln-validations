#!/bin/sh
set -eu

repo=/home/kery-qi/yf/ffmpeg
harness="$repo/row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness"

cd "$repo"
ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1 \
LSAN_OPTIONS=detect_leaks=1 \
"$harness"
