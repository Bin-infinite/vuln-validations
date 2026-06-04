# case-009 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `libr/util/format2.c` after `r_print_format_hexpairs` returns an attacker-controlled element count.
- Reason: the crafted `r_print_format2` format `b[2147483647]X` makes a one-byte field advance `i` to 1, then the `X` hexpairs field returns `INT_MAX`; `r_print_format_internal` overflows `i += size` at `format2.c:2532`, the immediate caller of the suspected `r_print_format_hexpairs` function.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: true (`libr/anal/d/types-windows.sdb.txt`, `radare2.csv`, and `row-validation-output/` were untracked)
- Binary: /home/kery-qi/yf/radare2/build
- Binary SHA-256: build directory provided; confirming artifacts are `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0` SHA-256 `aec607124c7b0b8dc0a5fd16ba4d29c4ee9722970303bb7f20f3a6f5a912aad8`, `/home/kery-qi/yf/radare2/build/binr/radare2/radare2` SHA-256 `ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8`, and harness `/home/kery-qi/yf/radare2/row-validation-output/case-009/build/pf2_hexpairs_overflow_harness` SHA-256 `9a6f69bbd06d3b807a758935f95f4ff52eb34f2b85fa4205100b4f828a62e9e8`
- Sanitizer family: UBSan with ASan-linked sanitized build

## Validation Mode

- Mode: library-harness
- Mode reason: `r_print_format2` is an exported `libr_util` API, while the suspected `r_print_format_hexpairs` function is a static helper inside that library. The `radare2` CLI `pf2` command has a separate preflight size calculation in the older `format.c` path and did not reach `format2.c` for the confirming input.
- Confirming target: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0` through exported API `r_print_format2`.
- Auxiliary harness used: yes

## Harness Details

- Harness used: yes
- Harness necessity: the vulnerable helper is static and the executable command path is blocked by an older formatter preflight before the `r_print_format2` call; calling the exported library API is the smallest stable way to validate the row's `format2.c` code.
- Related library: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- Related library API/entrypoint: `r_print_format2(RPrint *p, ut64 seek, const ut8 *buf, int len, const char *fmt, int mode, const char *setval, const char *field)`
- Harness design rationale: the harness allocates an `RPrint`, supplies a fixed 16-byte buffer, and calls `r_print_format2(..., "b[2147483647]X", R_PRINT_JSON, NULL, NULL)`. JSON mode avoids massive hexpair text output while still exercising `r_print_format_hexpairs`; the leading `b` makes `i == 1`, so adding the `X` field's returned `INT_MAX` count overflows deterministically.
- Harness evidence role: confirming evidence

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-009
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-009/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-009/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-009/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-009/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-009/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-009/artifacts
- Shared read-only artifacts: repository `/home/kery-qi/yf/radare2`, sanitizer build `/home/kery-qi/yf/radare2/build`

## Case

- ID: case-009
- File: libr/util/format2.c
- Function: r_print_format_hexpairs
- Type: Integer Overflow
- Notes: CSV row 9 from `/home/kery-qi/yf/radare2/radare2.csv`

## PoC

- Files: `/home/kery-qi/yf/radare2/row-validation-output/case-009/pocs/pf2_hexpairs_overflow_harness.c` SHA-256 `af60a58fdda77b5b7b18c56d1a0e69fafee17a863edd118d4ed0203dc0e91c25`; `/home/kery-qi/yf/radare2/row-validation-output/case-009/inputs/pf2j_hexpairs_overflow.r2` SHA-256 `8a685819627081cf4b7890a10ccfee5d786636d955bef52c7a26238725f87253`
- Build command: `cc -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer $(PKG_CONFIG_PATH=/home/kery-qi/yf/radare2/build/meson-uninstalled:/home/kery-qi/yf/radare2/build/meson-private pkg-config --cflags r_core) pocs/pf2_hexpairs_overflow_harness.c $(PKG_CONFIG_PATH=/home/kery-qi/yf/radare2/build/meson-uninstalled:/home/kery-qi/yf/radare2/build/meson-private pkg-config --libs r_core) ... -o build/pf2_hexpairs_overflow_harness`
- Command: `bash -lc 'export LD_LIBRARY_PATH=/home/kery-qi/yf/radare2/build/libr/anal:/home/kery-qi/yf/radare2/build/libr/arch:/home/kery-qi/yf/radare2/build/libr/asm:/home/kery-qi/yf/radare2/build/libr/bin:/home/kery-qi/yf/radare2/build/libr/bp:/home/kery-qi/yf/radare2/build/libr/config:/home/kery-qi/yf/radare2/build/libr/cons:/home/kery-qi/yf/radare2/build/libr/core:/home/kery-qi/yf/radare2/build/libr/debug:/home/kery-qi/yf/radare2/build/libr/egg:/home/kery-qi/yf/radare2/build/libr/esil:/home/kery-qi/yf/radare2/build/libr/flag:/home/kery-qi/yf/radare2/build/libr/fs:/home/kery-qi/yf/radare2/build/libr/io:/home/kery-qi/yf/radare2/build/libr/lang:/home/kery-qi/yf/radare2/build/libr/magic:/home/kery-qi/yf/radare2/build/libr/main:/home/kery-qi/yf/radare2/build/libr/muta:/home/kery-qi/yf/radare2/build/libr/reg:/home/kery-qi/yf/radare2/build/libr/search:/home/kery-qi/yf/radare2/build/libr/socket:/home/kery-qi/yf/radare2/build/libr/syscall:/home/kery-qi/yf/radare2/build/libr/util:/home/kery-qi/yf/radare2/build/subprojects/sdb; UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1 /home/kery-qi/yf/radare2/row-validation-output/case-009/build/pf2_hexpairs_overflow_harness'`
- Working directory: /home/kery-qi/yf/radare2
- Environment: `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`, `ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `LD_LIBRARY_PATH` pointing at the sanitizer build libraries
- Timeout: 10 seconds

## Evidence

- Run logs: `/home/kery-qi/yf/radare2/row-validation-output/case-009/runs/20260603T171003Z.stderr.txt` and `/home/kery-qi/yf/radare2/row-validation-output/case-009/runs/20260603T171030Z.stderr.txt`
- Exit code: 0 for both confirming recovery-mode runs; UBSan reported recoverable signed integer overflow diagnostics
- Sanitizer kind: UBSan
- Relevant excerpt: `../libr/util/format2.c:2532:8: runtime error: signed integer overflow: 1 + 2147483647 cannot be represented in type 'int'`
- Relevant stack/source frames: `r_print_format_internal` at `libr/util/format2.c:2532`, `r_print_format2` at `libr/util/format2.c:2898`, harness `main` at `pocs/pf2_hexpairs_overflow_harness.c:9`
- Run count: 2 confirming harness runs, plus exploratory executable/library runs retained under `runs/`

## Reasoning

The row points at `r_print_format_hexpairs` in `format2.c`. That helper normalizes only `size == -1`, preserves a large bracket count such as `2147483647`, and returns it to the caller. In the `X` case, `r_print_format_internal` assigns that return value to `size` and then performs `i += size`. The harness format starts with `b`, advancing `i` from 0 to 1, then invokes `X` with `size == INT_MAX`; UBSan reports signed overflow on `1 + 2147483647` at the immediate caller line following the `r_print_format_hexpairs` call. Because the stack reaches `r_print_format2` and the source line is adjacent to the suspected helper call, this validates the integer overflow hypothesis for this case.

## Limitations

The `radare2` executable `pf2` command was tested, but its command handler computes format size via the older `r_print_format_struct_size` implementation in `libr/util/format.c` before calling `r_print_format2`. For `b[2147483647]X`, that preflight reports a separate overflow in `format.c` and does not provide confirming evidence for `format2.c`. The confirming run therefore uses the public `libr_util` API directly. The sanitized build also emits unrelated SDB function-pointer UBSan diagnostics during `RPrint` setup; UBSan recovery mode was used so execution could reach the targeted formatter path.

## Remediation Hint

Clamp or reject bracket counts that would exceed the remaining buffer length or `INT_MAX - i` before returning from `r_print_format_hexpairs`, and guard every `i += size` or `i - oi` calculation in `r_print_format_internal` with checked signed arithmetic.
