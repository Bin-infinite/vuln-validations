#!/usr/bin/env bash
set -eu

OUT="/home/kery-qi/yf/imagemagick/row-validation-output/case-028"
MAGICK="/home/kery-qi/yf/imagemagick/build/utilities/magick"
BAD_TMP="$OUT/tmp/no-such-tmp"
BAD_CWD="$OUT/tmp/unwritable-cwd"
JNG_OUT="$OUT/tmp/poc-fail-temp.jng"

mkdir -p "$BAD_CWD"
chmod 0555 "$BAD_CWD"
rm -f "$JNG_OUT"

export MAGICK_TEMPORARY_PATH="$BAD_TMP"
export MAGICK_TMPDIR="$BAD_TMP"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1"
export ASAN_OPTIONS="abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1"
export LSAN_OPTIONS="detect_leaks=1:report_objects=1"

cd "$BAD_CWD"
exec "$MAGICK" -size 1x1 xc:red "JNG:$JNG_OUT"
