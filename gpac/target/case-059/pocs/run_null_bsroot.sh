#!/bin/sh
set -eu

case_dir="/home/kery-qi/yf/gpac/row-validation-output/case-059"
export LD_LIBRARY_PATH="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$case_dir/build/null_bsroot_harness"
