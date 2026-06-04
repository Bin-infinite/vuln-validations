#!/usr/bin/env bash
set -euo pipefail

case_dir="/home/kery-qi/yf/imagemagick/row-validation-output/case-056"
repo="/home/kery-qi/yf/imagemagick"
blocked_tmp="${case_dir}/inputs/not-a-directory.tmp"
out_file="${case_dir}/tmp/group4-output.g4"
preload="${case_dir}/build/fail_magick_temp_fdopen.so"

rm -f "${out_file}"

MAGICK_TEMPORARY_PATH="${blocked_tmp}" \
MAGICK_TMPDIR="${blocked_tmp}" \
TMPDIR="${blocked_tmp}" \
MAGICK_CONFIGURE_PATH="${case_dir}/inputs/config" \
LD_PRELOAD="${preload}" \
UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1" \
"${repo}/build/utilities/magick" -size 1x1 xc:white "GROUP4:${out_file}"
