#!/bin/sh
set -eu

RADARE2_BIN="${RADARE2_BIN:-/home/kery-qi/yf/radare2/build/binr/radare2/radare2}"
POC_DIR="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"

export ASAN_OPTIONS="detect_leaks=0:abort_on_error=1:symbolize=1"
export UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=0"

exec "$RADARE2_BIN" -N -q -a x86 -b 32 -i "$POC_DIR/pde_bits_uaf.r2" malloc://256
