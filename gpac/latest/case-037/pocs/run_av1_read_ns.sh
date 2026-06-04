#!/usr/bin/env bash
set -euo pipefail

case_dir="/tmp/gpac-latest-recheck-20260604/cases/case-037"
repo="/tmp/gpac-latest-wt"
lib="$repo/build/sanitizer/bin/gcc/libgpac.so"
harness="$case_dir/build/av1_read_ns_harness"
src="$case_dir/pocs/av1_read_ns_harness.c"
n="${1:-4294967295}"

offset="$(readelf -Ws "$lib" | grep ' av1_read_ns$' | awk '{ print "0x" $2; exit }')"
if [[ -z "$offset" ]]; then
	echo "could not find local av1_read_ns symbol in $lib" >&2
	exit 2
fi

clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined \
	-DGPAC_HAVE_CONFIG_H \
	-I"$repo/include" -I"$repo/build/sanitizer" \
	"$src" -ldl -o "$harness"

exec "$harness" "$lib" "$offset" "$n"
