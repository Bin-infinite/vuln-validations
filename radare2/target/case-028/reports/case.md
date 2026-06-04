# case-028 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `r_str_replace`
- Reason: Two captured validator runs reproduce `signed integer overflow: 2147483639 + 31 cannot be represented in type 'int'` at `libr/util/str.c:956`.

## Target

- Repository: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- Worktree dirty at init: `True`
- Binary: `/home/kery-qi/yf/radare2/build`
- Binary SHA-256: build directory; direct file hash is not applicable. Confirming shared library `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0` SHA-256 `aec607124c7b0b8dc0a5fd16ba4d29c4ee9722970303bb7f20f3a6f5a912aad8`.
- Sanitizer family: ASan and UBSan instrumentation is present in `libr_util`; UBSan produced the confirming diagnostic.

## Validation Mode

- Mode: library-harness
- Mode reason: `r_str_replace` is exported by `libr_util` and declared in the public util header, so validating the library API with a small linked harness is appropriate.
- Confirming target: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- Auxiliary harness used: no; the harness is the confirming validation target driver.

## Harness Details

- Harness used: yes
- Harness necessity: The suspected code is a utility-library string API rather than a standalone parser with a single executable input format. A harness is needed to call `r_str_replace` directly with controlled `str`, `key`, and `val` operands.
- Related library: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- Related library API/entrypoint: `r_str_replace(char *str, const char *key, const char *val, int g)`
- Harness design rationale: The harness allocates a minimal mutable string and calls the exported API. It interposes `strlen` only while the API call is active to model the boundary condition where `slen` is near `INT_MAX` and `vlen - klen` is positive. This drives the exact signed `int` addition in the library without requiring a multi-gigabyte allocation in the validation workspace.
- Harness evidence role: confirming evidence for the library-harness validation mode.

## Workspace

- Output directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028`
- Workspace directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028/workspace`
- Build directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028/build`
- PoC directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028/pocs`
- Input directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028/inputs`
- Run directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028/runs`
- Artifact directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028/artifacts`
- Shared read-only artifacts: repository checkout and sanitized build under `/home/kery-qi/yf/radare2/build`

## Case

- ID: `case-028`
- File: `libr/util/str.c`
- Function: `r_str_replace`
- Type: `Integer Overflow`
- Notes: CSV row 28 provided only file, function, id, and vulnerability type.

## PoC

- Files: `/home/kery-qi/yf/radare2/row-validation-output/case-028/pocs/r_str_replace_int_overflow_harness.c`; compiled harness `/home/kery-qi/yf/radare2/row-validation-output/case-028/pocs/r_str_replace_int_overflow_harness`
- Harness source SHA-256: `a7240c1b44e4409bf1417a2910f9b519614da099af94a35595e4691041f9bea2`
- Harness binary SHA-256: `183ad966a9be29e8934b66eb595c1966a3e22a67a7e0372fc64cbcaec12518d8`
- Build command: `export PKG_CONFIG_PATH=/home/kery-qi/yf/radare2/build/meson-uninstalled; gcc -g -O0 -fsanitize=address,undefined -fno-builtin-strlen -Wl,-rpath,/home/kery-qi/yf/radare2/build/libr/util -o /home/kery-qi/yf/radare2/row-validation-output/case-028/pocs/r_str_replace_int_overflow_harness /home/kery-qi/yf/radare2/row-validation-output/case-028/pocs/r_str_replace_int_overflow_harness.c $(pkg-config --cflags --libs r_util)`
- Command: `/home/kery-qi/yf/radare2/row-validation-output/case-028/pocs/r_str_replace_int_overflow_harness`
- Working directory: `/home/kery-qi/yf/radare2/row-validation-output/case-028`
- Environment: captured by `validate_case.py run`; key options include `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1` and `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`
- Timeout: 10 seconds

## Evidence

- Run log: `/home/kery-qi/yf/radare2/row-validation-output/case-028/runs/20260603T172920Z.stderr.txt`
- Reproduction run log: `/home/kery-qi/yf/radare2/row-validation-output/case-028/runs/20260603T172932Z.stderr.txt`
- Exit code: `1` for both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `../libr/util/str.c:956:9: runtime error: signed integer overflow: 2147483639 + 31 cannot be represented in type 'int'`
- Relevant stack/source frames: `#0 r_str_replace /home/kery-qi/yf/radare2/build/../libr/util/str.c:956`; `#1 main /home/kery-qi/yf/radare2/row-validation-output/case-028/pocs/r_str_replace_int_overflow_harness.c:50`
- Captured run JSON: `/home/kery-qi/yf/radare2/row-validation-output/case-028/runs/20260603T172920Z.run.json`; `/home/kery-qi/yf/radare2/row-validation-output/case-028/runs/20260603T172932Z.run.json`
- Setup issue: `/home/kery-qi/yf/radare2/row-validation-output/case-028/runs/20260603T172845Z.stderr.txt` records an initial harness-linking setup failure where ASan runtime ordering was wrong; it is not used as confirming evidence.

## Reasoning

`r_str_replace` stores `strlen` results in signed `int` locals (`klen`, `vlen`, and `slen`). When replacing a shorter key with a longer value, it computes `slen += vlen - klen` before reallocating and moving the tail. The harness drives `slen` to `INT_MAX - 8`, `klen` to `1`, and `vlen` to `32`, so the library executes `2147483639 + 31` in a signed `int`. UBSan reports this at the suspected source line in the suspected function, and a second identical run confirms reproducibility.

The evidence validates the integer-overflow hypothesis for the library API. The overflow is not reported in unrelated setup code or a dependency; the top stack frame is `r_str_replace` in `libr/util/str.c`.

## Limitations

The harness uses `strlen` interposition to avoid allocating and scanning a real string larger than `INT_MAX` bytes. This is a boundary-modeling harness rather than an end-user input file. It confirms that the arithmetic in `r_str_replace` is sanitizer-detectable and unsafe for very large C strings, but it does not show a specific radare2 executable command that supplies such a string.

## Remediation Hint

Use `size_t` for string lengths and overflow-checked size calculations before `realloc` and `memmove`. Reject replacements when the computed output length would exceed `SIZE_MAX - 1` or the project-defined maximum allocation size.
