#!/bin/sh
set -eu

case_dir="/tmp/gpac-latest-recheck-20260604/cases/case-059"
export LD_LIBRARY_PATH="/tmp/gpac-latest-wt/bin/gcc${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$case_dir/build/null_bsroot_harness"
