#!/bin/sh
set -eu

case_dir="/home/kery-qi/yf/radare2/row-validation-output/case-015"
repo="/home/kery-qi/yf/radare2"
cc="${CC:-cc}"

"$cc" \
	-fsanitize=address,undefined -fno-omit-frame-pointer -g -O1 \
	-I"$repo/build" -I"$repo" -I"$repo/libr/include" -I"$repo/shlr/java" \
	-I"$repo/shlr/spp" -I"$repo/subprojects/sdb/include" -I"$repo/shlr/zip/zlib" \
	"$case_dir/pocs/line_number_table_oob_harness.c" \
	"$repo/build/shlr/libr2java.a" "$repo/build/libr/util/libr_util.so.6.0.0" \
	-Wl,-rpath,"$repo/build/libr/util" \
	-ldl -lm -pthread -lutil -o "$case_dir/build/line_number_table_oob_harness"

export LD_LIBRARY_PATH="$repo/build/libr/util${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
"$case_dir/build/line_number_table_oob_harness"
