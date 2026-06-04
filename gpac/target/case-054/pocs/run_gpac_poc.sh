#!/bin/sh
set -eu

CASE_DIR="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
GPAC_BIN="/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac"
INPUT="${1:-$CASE_DIR/inputs/tiny.m2v}"

exec "$GPAC_BIN" -i "$INPUT":ext=m2v rfmpgvid -o null
