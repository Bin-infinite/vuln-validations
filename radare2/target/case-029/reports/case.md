# case-029 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: AddressSanitizer allocation-size-too-big diagnostic in a confirming library harness run.
- Reason: The harness drives `r_str_word_get0set` with `stralen == INT_MAX` and a two-byte replacement string. The function computes a wrapped signed `int nlen`, passes `nlen + 2` to `malloc`, and ASan reports the resulting impossible allocation with a stack frame at `libr/util/str.c:452`.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build
- Binary SHA-256: build directory was supplied; confirming shared library `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0` SHA-256 `aec607124c7b0b8dc0a5fd16ba4d29c4ee9722970303bb7f20f3a6f5a912aad8`
- Sanitizer family: ASan and UBSan build; confirming diagnostic is ASan.

## Validation Mode

- Mode: library-harness
- Mode reason: `r_str_word_get0set` is exported from `libr_util` as a reusable library API in `libr/include/r_util/r_str.h`, and the provided sanitized build contains `build/libr/util/libr_util.so.6.0.0` with ASan/UBSan instrumentation.
- Confirming target: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- Auxiliary harness used: no; the harness is the confirming evidence for the library target.

## Harness Details

- Harness used: yes
- Harness necessity: The vulnerable function is a library routine rather than a standalone executable input parser. A direct harness is the smallest reliable way to exercise the exported `libr_util` API with boundary-sized `stralen` operands.
- Related library: `libr_util` shared library at `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- Related library API/entrypoint: `r_str_word_get0set(char *stra, int stralen, int idx, const char *newstr, int *newlen)`
- Harness design rationale: The harness allocates a two-byte tokenized string containing two NUL bytes, passes index 0 so `p` resolves to `stra`, sets `stralen` to `INT_MAX`, and uses `"AA"` as `newstr`. This makes `blen` become `INT_MAX - 1` and makes `nlen` wrap through the `int` assignment before `malloc(nlen + 2)`.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-029
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-029/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-029/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-029/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-029/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-029/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-029/artifacts
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/radare2`; sanitized build directory `/home/kery-qi/yf/radare2/build`

## Case

- ID: case-029
- File: libr/util/str.c
- Function: r_str_word_get0set
- Type: Integer Overflow
- Notes: CSV row supplied no extra notes.

## PoC

- Files: `/home/kery-qi/yf/radare2/row-validation-output/case-029/pocs/r_str_word_get0set_overflow.c` SHA-256 `fde3bf8afed8851b247f388e3bd39a7b888e91e6e4d8abf7641bb11f567bbaf2`; `/home/kery-qi/yf/radare2/row-validation-output/case-029/pocs/run_poc.sh` SHA-256 `43a117c81e5e4cba91ade87f653af9a4f64458883ec61ce6255a575204fbb46f`; harness binary `/home/kery-qi/yf/radare2/row-validation-output/case-029/build/r_str_word_get0set_overflow` SHA-256 `a25f51ff0fc8e140ead62462dcc7e91f5deec730d6e8f6a6a703d2c6b66167a5`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/radare2/row-validation-output/case-029 --cwd /home/kery-qi/yf/radare2 --timeout 10 -- bash -lc 'ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=0 UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 /home/kery-qi/yf/radare2/row-validation-output/case-029/build/r_str_word_get0set_overflow'`
- Working directory: /home/kery-qi/yf/radare2
- Environment: confirming run uses `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=0` and `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Timeout: 10 seconds

## Evidence

- Run log: confirming logs `/home/kery-qi/yf/radare2/row-validation-output/case-029/runs/20260603T172926Z.stderr.txt` and `/home/kery-qi/yf/radare2/row-validation-output/case-029/runs/20260603T172954Z.stderr.txt`
- Exit code: -6 for both confirming strict ASan runs
- Sanitizer kind: ASan
- Relevant excerpt: `ERROR: AddressSanitizer: requested allocation size 0xffffffff80000002 ... exceeds maximum supported size`; `#1 ... r_str_word_get0set /home/kery-qi/yf/radare2/build/../libr/util/str.c:452`; `SUMMARY: AddressSanitizer: allocation-size-too-big ... in malloc`
- Relevant stack/source frames: `malloc` -> `r_str_word_get0set` at `/home/kery-qi/yf/radare2/libr/util/str.c:452` -> harness `main` at `/home/kery-qi/yf/radare2/row-validation-output/case-029/pocs/r_str_word_get0set_overflow.c:18`

## Reasoning

The suspected function stores length calculations in signed `int` locals even though `strlen` returns `size_t` and `stralen` is caller controlled. With the harness input, `alen` is 0, `blen` becomes `INT_MAX - 1`, and adding a two-byte replacement makes the intended length exceed `INT_MAX`. The value stored in `nlen` wraps to a negative `int`; `malloc(nlen + 2)` then receives a huge `size_t`, which ASan rejects. The stack links the sanitizer report directly to the suspected function and source line, and the strict confirming command reproduced twice.

## Limitations

The sanitizer diagnostic is ASan allocation-size-too-big rather than a UBSan signed-overflow diagnostic, because the most visible failure is the wrapped length being used as an allocation size. The harness intentionally calls the library API directly and does not prove reachability from a specific radare2 CLI command. The supplied build directory was used read-only except for the separate case harness binary.

## Remediation Hint

Use `size_t` for length arithmetic, reject negative or inconsistent `stralen`, and check every addition for overflow before allocating or copying. In particular, validate `alen`, `blen`, and `strlen(newstr)` before computing `nlen` and passing it to `malloc`.
