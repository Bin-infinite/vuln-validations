#!/usr/bin/env bash
set -eu

case_dir="$(cd "$(dirname "$0")/.." && pwd)"
repo="/home/kery-qi/yf/ffmpeg"

"$case_dir/build/adx_parser_overflow_harness"
