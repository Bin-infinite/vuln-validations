#!/usr/bin/env bash
set -euo pipefail

CASE_DIR="$(cd "$(dirname "$0")/.." && pwd)"
REPO=/home/kery-qi/yf/gpac
SAN_BIN="$REPO/build/sanitizer/bin/gcc"

export LD_LIBRARY_PATH="$SAN_BIN${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
"$CASE_DIR/build/q_enc_unit_sphere_harness" 33
