#!/usr/bin/env bash
set -euo pipefail

ROOT="/home/kery-qi/yf/radare2-latest-1c97488"
OUT="/home/kery-qi/yf/radare2/latest-validation-output"
CC="${CC:-clang}"
PKG_CONFIG_PATH="$ROOT/build/meson-uninstalled:$ROOT/build/meson-private"
export PKG_CONFIG_PATH

R2="$ROOT/build/binr/radare2/radare2"
RABIN2="$ROOT/build/binr/rabin2/rabin2"
LD_LIBRARY_PATH="$(find "$ROOT/build/libr" "$ROOT/build/subprojects" -type d 2>/dev/null | paste -sd:)${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export LD_LIBRARY_PATH

ASAN_BASE="symbolize=1:detect_leaks=0:allocator_may_return_null=1"
UBSAN_CONT="halt_on_error=0:print_stacktrace=1"
UBSAN_QUIET="halt_on_error=0:print_stacktrace=0"

clean_libs() {
	pkg-config --libs "$@" | sed -E 's/(^| )-lasan( |$)/ /g; s/(^| )-lubsan( |$)/ /g'
}

compile_case() {
	local case_id="$1"
	shift
	local dir="$OUT/case-$case_id/runs"
	mkdir -p "$dir"
	printf '%q ' "$@" >"$dir/latest-rerun.compile-command.txt"
	printf '\n' >>"$dir/latest-rerun.compile-command.txt"
	"$@" >"$dir/latest-rerun.compile.stdout.txt" 2>"$dir/latest-rerun.compile.stderr.txt"
}

run_case() {
	local case_id="$1"
	local name="$2"
	local timeout_s="$3"
	shift 3
	local dir="$OUT/case-$case_id/runs"
	mkdir -p "$dir"
	printf '%q ' "$@" >"$dir/$name.command.txt"
	printf '\n' >>"$dir/$name.command.txt"
	set +e
	timeout "$timeout_s" "$@" >"$dir/$name.stdout.txt" 2>"$dir/$name.stderr.txt"
	local rc=$?
	set -e
	printf '%s\n' "$rc" >"$dir/$name.exitcode.txt"
}

compile_case 009 bash -lc \
	"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
	\$(pkg-config --cflags r_util) \
	-o '$OUT/case-009/build/pf2_hexpairs_overflow_harness.latest-rerun' \
	'$OUT/case-009/pocs/pf2_hexpairs_overflow_harness.c' \
	\$(pkg-config --libs r_util | sed -E 's/(^| )-lasan( |$)/ /g; s/(^| )-lubsan( |$)/ /g')"

compile_case 012 bash -lc \
	"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
	\$(pkg-config --cflags r_io) \
	-o '$OUT/case-012/build/harness_rebase_v2.latest-rerun' \
	'$OUT/case-012/build/harness_rebase_v2_latest.c' \
	\$(pkg-config --libs r_io | sed -E 's/(^| )-lasan( |$)/ /g; s/(^| )-lubsan( |$)/ /g')"

compile_case 027 bash -lc \
	"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
	\$(pkg-config --cflags r_util) \
	-o '$OUT/case-027/build/r_str_append_overflow_harness.latest-rerun' \
	'$OUT/case-027/pocs/r_str_append_overflow_harness.c' \
	\$(pkg-config --libs r_util | sed -E 's/(^| )-lasan( |$)/ /g; s/(^| )-lubsan( |$)/ /g')"

compile_case 028 bash -lc \
	"$CC -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer -fno-builtin-strlen \
	\$(pkg-config --cflags r_util) \
	-o '$OUT/case-028/build/r_str_replace_int_overflow_harness.latest-rerun' \
	'$OUT/case-028/pocs/r_str_replace_int_overflow_harness.c' \
	\$(pkg-config --libs r_util | sed -E 's/(^| )-lasan( |$)/ /g; s/(^| )-lubsan( |$)/ /g')"

compile_case 029 bash -lc \
	"$CC -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer \
	\$(pkg-config --cflags r_util) \
	-o '$OUT/case-029/build/r_str_word_get0set_overflow.latest-rerun' \
	'$OUT/case-029/pocs/r_str_word_get0set_overflow.c' \
	\$(pkg-config --libs r_util | sed -E 's/(^| )-lasan( |$)/ /g; s/(^| )-lubsan( |$)/ /g')"

run_case 009 latest-rerun 20 env ASAN_OPTIONS="abort_on_error=0:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_CONT" \
	"$OUT/case-009/build/pf2_hexpairs_overflow_harness.latest-rerun"

run_case 012 latest-rerun 20 env ASAN_OPTIONS="abort_on_error=0:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_CONT" \
	"$OUT/case-012/build/harness_rebase_v2.latest-rerun" "$OUT/case-012/inputs/dsc-page-size-zero.cache"

run_case 027 latest-rerun 180 env ASAN_OPTIONS="abort_on_error=0:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_CONT" \
	"$OUT/case-027/build/r_str_append_overflow_harness.latest-rerun"

run_case 028 latest-rerun 20 env ASAN_OPTIONS="abort_on_error=1:$ASAN_BASE" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-028/build/r_str_replace_int_overflow_harness.latest-rerun"

run_case 029 latest-rerun 20 env ASAN_OPTIONS="abort_on_error=1:$ASAN_BASE" UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1" \
	"$OUT/case-029/build/r_str_word_get0set_overflow.latest-rerun"

run_case 007 latest-rerun 120 env ASAN_OPTIONS="abort_on_error=0:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_CONT" \
	"$R2" -q -n -N -e scr.color=0 -e scr.interactive=false -e asm.arch=x86 -e asm.bits=64 \
	-c aobj -c 'q!' "$OUT/case-007/inputs/x86_mov_rip.bin"

run_case 008 latest-rerun 120 env ASAN_OPTIONS="abort_on_error=0:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_CONT" \
	"$R2" -q -N -n -e scr.color=false -e scr.interactive=false \
	-c "aos 268435456" -c 'q!' "$OUT/case-008/inputs/onebyte.bin"

run_case 018 latest-rerun 120 env ASAN_OPTIONS="abort_on_error=1:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_QUIET" \
	"$R2" -N -q -a x86 -b 32 -i "$OUT/case-018/pocs/pde_bits_uaf.r2" -c 'q!' malloc://256

run_case 031 latest-rerun 180 env ASAN_OPTIONS="abort_on_error=0:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_CONT" \
	"$R2" -q -n -N -e scr.color=0 -e scr.interactive=false \
	-i "$OUT/case-031/inputs/pb-int-overflow.r2" -c 'q!' malloc://1

run_case 032 latest-rerun 120 env ASAN_OPTIONS="abort_on_error=1:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_QUIET" \
	"$R2" -q -e scr.color=0 -e cmd.load=o-. -c 'q!' "$OUT/case-032/inputs/probe.elf"

run_case 011 latest-rerun 60 env ASAN_OPTIONS="abort_on_error=1:$ASAN_BASE" UBSAN_OPTIONS="$UBSAN_QUIET" \
	"$RABIN2" -H "$OUT/case-011/inputs/zero-page-size-kernelcache.macho"
