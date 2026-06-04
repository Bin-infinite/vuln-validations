#!/usr/bin/env bash
set -euo pipefail

ROOT="/home/kery-qi/yf/radare2-latest-1c97488"
OUT="/home/kery-qi/yf/radare2/latest-validation-output"
CC="${CC:-clang}"
PKG_CONFIG_PATH="$ROOT/build/meson-uninstalled:$ROOT/build/meson-private"
export PKG_CONFIG_PATH

R2="$ROOT/build/binr/radare2/radare2"
RABIN2="$ROOT/build/binr/rabin2/rabin2"

libpath() {
	find "$ROOT/build/libr" "$ROOT/build/subprojects" -type d 2>/dev/null | paste -sd:
}

export LD_LIBRARY_PATH="$(libpath)${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
BASE_ASAN="symbolize=1:detect_leaks=0:allocator_may_return_null=1"
BASE_UBSAN="print_stacktrace=1:halt_on_error=0"

run_capture() {
	local case_id="$1"
	local timeout_s="$2"
	shift 2
	local dir="$OUT/case-$case_id/runs"
	mkdir -p "$dir"
	printf '%q ' "$@" >"$dir/latest.command.txt"
	printf '\n' >>"$dir/latest.command.txt"
	set +e
	timeout "$timeout_s" "$@" >"$dir/latest.stdout.txt" 2>"$dir/latest.stderr.txt"
	local rc=$?
	set -e
	printf '%s\n' "$rc" >"$dir/latest.exitcode.txt"
}

compile_common() {
	local case_id="$1"
	shift
	local dir="$OUT/case-$case_id/runs"
	mkdir -p "$dir"
	printf '%q ' "$@" >"$dir/latest.compile-command.txt"
	printf '\n' >>"$dir/latest.compile-command.txt"
	"$@" >"$dir/latest.compile.stdout.txt" 2>"$dir/latest.compile.stderr.txt"
}

compile_case_001() {
	compile_common 001 "$CC" -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		-I"$ROOT/libr/include" -I"$ROOT/build" \
		-o "$OUT/case-001/build/r_read_be16_null_harness" \
		"$OUT/case-001/pocs/r_read_be16_null_harness.c"
}

compile_case_002() {
	compile_common 002 "$CC" -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		-I"$ROOT/libr/include" -I"$ROOT/build" \
		-o "$OUT/case-002/build/r_read_at_le64_null_harness" \
		"$OUT/case-002/pocs/r_read_at_le64_null_harness.c"
}

compile_case_009() {
	compile_common 009 bash -lc \
		"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		\$(pkg-config --cflags r_util) \
		-o '$OUT/case-009/build/pf2_hexpairs_overflow_harness' \
		'$OUT/case-009/pocs/pf2_hexpairs_overflow_harness.c' \
		\$(pkg-config --libs r_util)"
}

compile_case_010() {
	cat >"$OUT/case-010/build/hexpairs_direct_latest.c" <<EOF
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

#include "$ROOT/libr/util/format.c"

int main(void) {
	const size_t map_size = (size_t)INT_MAX + 1U;
	ut8 *buf = mmap(NULL, map_size, PROT_READ | PROT_WRITE,
		MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
	if (buf == MAP_FAILED) {
		perror("mmap");
		return 2;
	}

	buf[INT_MAX - 1] = 0x41;
	buf[INT_MAX] = 0x42;

	RPrint print = {0};
	RPrintFormat pf = {0};
	pf.p = &print;
	pf.mode = R_PRINT_DOT;
	int ret = r_print_format_hexpairs(&pf, NULL, 0, buf, INT_MAX - 1, 3);

	munmap(buf, map_size);
	return ret < 0 ? 1 : 0;
}
EOF
	compile_common 010 bash -lc \
		"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		-I'$ROOT/build' -I'$ROOT/libr/include' -I'$ROOT/subprojects/sdb/include' \
		-L'$ROOT/build/libr/util' -Wl,-rpath,'$ROOT/build/libr/util' \
		-Wl,-rpath,'$ROOT/build/subprojects/sdb' \
		-o '$OUT/case-010/build/hexpairs_direct_harness' \
		'$OUT/case-010/build/hexpairs_direct_latest.c' \
		'$ROOT/build/libr/util/libr_util.so.6.1.7' -ldl -lm -pthread -lutil -llz4"
}

compile_case_012() {
	sed "s#/home/kery-qi/yf/radare2/libr/io/p/io_dsc.c#$ROOT/libr/io/p/io_dsc.c#" \
		"$OUT/case-012/pocs/harness_rebase_v2.c" \
		>"$OUT/case-012/build/harness_rebase_v2_latest.c"
	compile_common 012 bash -lc \
		"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		\$(pkg-config --cflags r_io) \
		-o '$OUT/case-012/build/harness_rebase_v2' \
		'$OUT/case-012/build/harness_rebase_v2_latest.c' \
		\$(pkg-config --libs r_io)"
}

compile_case_015() {
	cat >"$OUT/case-015/build/line_number_table_oob_latest.c" <<EOF
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "$ROOT/shlr/java/class.c"

static const ut8 init_class[] = {
	0xca, 0xfe, 0xba, 0xbe,
	0x00, 0x00, 0x00, 0x34,
	0x00, 0x02,
	0x01, 0x00, 0x0f,
	'L', 'i', 'n', 'e', 'N', 'u', 'm', 'b', 'e', 'r', 'T', 'a', 'b', 'l', 'e',
	0x00, 0x01,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00
};

int main(void) {
	RBinJavaObj bin;
	memset (&bin, 0, sizeof (bin));
	if (!r_bin_java_new_bin (&bin, 0, NULL, init_class, sizeof (init_class))) {
		fprintf (stderr, "failed to initialize Java parser state\n");
		return 2;
	}
	ut8 *attr = (ut8 *)malloc (6);
	if (!attr) {
		return 3;
	}
	memset (attr, 0, 6);
	attr[1] = 1;
	RBinJavaAttrInfo *parsed = r_bin_java_line_number_table_attr_new (&bin, attr, 6, 0x100);
	fprintf (stderr, "parsed=%p\n", (void *)parsed);
	free (attr);
	return parsed ? 0 : 1;
}
EOF
	compile_common 015 "$CC" -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		-I"$ROOT/build" -I"$ROOT" -I"$ROOT/libr/include" -I"$ROOT/shlr/java" \
		-I"$ROOT/shlr/spp" -I"$ROOT/subprojects/sdb/include" -I"$ROOT/shlr/zip/zlib" \
		"$OUT/case-015/build/line_number_table_oob_latest.c" \
		"$ROOT/build/libr/util/libr_util.so.6.1.7" \
		-Wl,-rpath,"$ROOT/build/libr/util" \
		-ldl -lm -pthread -lutil -o "$OUT/case-015/build/line_number_table_oob_harness"
}

compile_case_027() {
	compile_common 027 bash -lc \
		"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		\$(pkg-config --cflags r_util) \
		-o '$OUT/case-027/build/r_str_append_overflow_harness' \
		'$OUT/case-027/pocs/r_str_append_overflow_harness.c' \
		\$(pkg-config --libs r_util)"
}

compile_case_028() {
	compile_common 028 bash -lc \
		"$CC -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer -fno-builtin-strlen \
		\$(pkg-config --cflags r_util) \
		-o '$OUT/case-028/build/r_str_replace_int_overflow_harness' \
		'$OUT/case-028/pocs/r_str_replace_int_overflow_harness.c' \
		\$(pkg-config --libs r_util)"
}

compile_case_029() {
	compile_common 029 bash -lc \
		"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
		\$(pkg-config --cflags r_util) \
		-o '$OUT/case-029/build/r_str_word_get0set_overflow' \
		'$OUT/case-029/pocs/r_str_word_get0set_overflow.c' \
		\$(pkg-config --libs r_util)"
}

compile_case_001
compile_case_002
compile_case_009
compile_case_010
compile_case_012
compile_case_015
compile_case_027
compile_case_028
compile_case_029

run_capture 001 10 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-001/build/r_read_be16_null_harness"

run_capture 002 10 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-002/build/r_read_at_le64_null_harness" 1

run_capture 007 20 env ASAN_OPTIONS="abort_on_error=0:$BASE_ASAN" UBSAN_OPTIONS="$BASE_UBSAN" \
	"$R2" -q -n -e scr.color=0 -e asm.arch=x86 -e asm.bits=64 -c aobj -c q \
	"$OUT/case-007/inputs/x86_mov_rip.bin"

run_capture 008 20 env ASAN_OPTIONS="abort_on_error=0:$BASE_ASAN" UBSAN_OPTIONS="$BASE_UBSAN" \
	"$R2" -q -N -n -e scr.color=false -c "aos 268435456" -c q \
	"$OUT/case-008/inputs/onebyte.bin"

run_capture 009 10 env ASAN_OPTIONS="abort_on_error=0:$BASE_ASAN" UBSAN_OPTIONS="$BASE_UBSAN" \
	"$OUT/case-009/build/pf2_hexpairs_overflow_harness"

run_capture 010 20 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-010/build/hexpairs_direct_harness"

run_capture 011 30 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=0" \
	"$RABIN2" -H "$OUT/case-011/inputs/zero-page-size-kernelcache.macho"

run_capture 012 10 env ASAN_OPTIONS="abort_on_error=0:$BASE_ASAN" UBSAN_OPTIONS="$BASE_UBSAN" \
	"$OUT/case-012/build/harness_rebase_v2" "$OUT/case-012/inputs/dsc-page-size-zero.cache"

run_capture 015 20 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-015/build/line_number_table_oob_harness"

run_capture 018 20 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=0" \
	"$R2" -N -q -a x86 -b 32 -i "$OUT/case-018/pocs/pde_bits_uaf.r2" malloc://256

run_capture 027 120 env ASAN_OPTIONS="abort_on_error=0:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-027/build/r_str_append_overflow_harness"

run_capture 028 10 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-028/build/r_str_replace_int_overflow_harness"

run_capture 029 10 env ASAN_OPTIONS="abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=0" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-029/build/r_str_word_get0set_overflow"

run_capture 031 45 env ASAN_OPTIONS="abort_on_error=0:$BASE_ASAN" UBSAN_OPTIONS="$BASE_UBSAN" \
	"$R2" -q -n -N -e scr.color=0 -e scr.interactive=false \
	-i "$OUT/case-031/inputs/pb-int-overflow.r2" malloc://1

run_capture 032 20 env ASAN_OPTIONS="abort_on_error=1:$BASE_ASAN" UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=0" \
	"$R2" -q -e scr.color=0 -e cmd.load=o-. -c q "$OUT/case-032/inputs/probe.elf"

printf 'latest validation runs complete under %s\n' "$OUT"
