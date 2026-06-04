#!/usr/bin/env bash
set -eu

case_dir="$(cd "$(dirname "$0")/.." && pwd)"
payload="$(tr -d '\n' < "$case_dir/inputs/outfor_128.txt")"

exec /home/kery-qi/yf/openjpeg/build/bin/opj_decompress -OutFor "$payload"
