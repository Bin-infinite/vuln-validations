#!/bin/sh
set -eu

case_dir="$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)"
"$case_dir/build/pdf2jp2_asan" "$case_dir/inputs/many_jpxdecode.pdf"
