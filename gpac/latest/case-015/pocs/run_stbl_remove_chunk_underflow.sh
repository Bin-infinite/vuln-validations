#!/bin/sh
set -eu

OUT="/tmp/gpac-latest-recheck-20260604/cases/case-015"
"$OUT/build/stbl_remove_chunk_underflow_harness"
