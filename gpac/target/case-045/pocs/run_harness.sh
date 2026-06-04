#!/bin/sh
set -eu

export LD_LIBRARY_PATH=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
exec /home/kery-qi/yf/gpac/row-validation-output/case-045/build/release_segment_null \
  /home/kery-qi/yf/gpac/row-validation-output/case-045/inputs/extk_no_mdia.mp4
