#!/usr/bin/env bash
set -eu

BIN="${BIN:-/home/kery-qi/yf/openjpeg/build/bin/opj_compress}"
ARG_FILE="${ARG_FILE:-/home/kery-qi/yf/openjpeg/row-validation-output/case-006/inputs/outfor_arg.txt}"

exec "$BIN" -OutFor "$(tr -d '\n' < "$ARG_FILE")"
