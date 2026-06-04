#!/bin/sh
set -eu

export LD_LIBRARY_PATH=/tmp/gpac-latest-wt/bin/gcc${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
exec /tmp/gpac-latest-recheck-20260604/cases/case-045/build/release_segment_null \
  /tmp/gpac-latest-recheck-20260604/cases/case-045/inputs/extk_no_mdia.mp4
