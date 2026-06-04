# case-027 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `r_str_append`.
- Reason: Two captured runs of a harness linked to the sanitized `libr_util.so` reached `libr/util/str.c:870` and UBSan reported `2147483647 + 1` overflowing `int`.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build
- Binary SHA-256: `build/libr/util/libr_util.so.6.0.0` = `aec607124c7b0b8dc0a5fd16ba4d29c4ee9722970303bb7f20f3a6f5a912aad8`
- Sanitizer family: ASan and UBSan (`-fsanitize=address,undefined` in `build/build.ninja`; UBSan produced the confirming diagnostic)

## Validation Mode

- Mode: library-harness
- Mode reason: `r_str_append` is exported from the radare2 utility library (`libr/util/libr_util.so.6.0.0`) as a general string API, and the provided sanitizer target is a build directory containing sanitized shared libraries. A harness is the smallest stable way to call this library API with boundary-size operands.
- Confirming target: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- Auxiliary harness used: no; the harness is the confirming evidence for this library case.

## Harness Details

- Harness used: yes
- Harness necessity: The suspected function is a library API rather than a standalone parser or executable-only code path, so validation requires a small caller that links against the sanitized utility library and supplies controlled string lengths.
- Related library: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0` (`libr/util`)
- Related library API/entrypoint: `r_str_append(char *ptr, const char *string)`
- Harness design rationale: The harness allocates a normal heap prefix string, then maps a read-only virtual string of length `INT_MAX` using repeated page mappings. This drives the real `strlen` calls in `r_str_append` to set `slen` to `2147483647` and `plen` to `1` without allocating 2 GiB of physical memory.
- Harness evidence role: confirming evidence; both sanitizer-detected runs execute the harness linked to the sanitized `libr_util.so`.

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-027
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-027/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-027/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-027/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-027/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-027/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-027/artifacts
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/radare2`; sanitized build directory `/home/kery-qi/yf/radare2/build`

## Case

- ID: case-027
- File: libr/util/str.c
- Function: r_str_append
- Type: Integer Overflow
- Notes: 

## PoC

- Files: `/home/kery-qi/yf/radare2/row-validation-output/case-027/pocs/r_str_append_overflow_harness.c`; `/home/kery-qi/yf/radare2/row-validation-output/case-027/pocs/run_r_str_append_overflow.sh`; binary `/home/kery-qi/yf/radare2/row-validation-output/case-027/build/r_str_append_overflow_harness`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/radare2/row-validation-output/case-027 --cwd /home/kery-qi/yf/radare2 --timeout 120 -- /home/kery-qi/yf/radare2/row-validation-output/case-027/build/r_str_append_overflow_harness`
- Working directory: `/home/kery-qi/yf/radare2`
- Environment: ASAN_OPTIONS/UBSAN_OPTIONS/MSAN_OPTIONS/TSAN_OPTIONS/LSAN_OPTIONS captured in run JSON
- Timeout: 120 seconds

## Evidence

- Run log: `/home/kery-qi/yf/radare2/row-validation-output/case-027/runs/20260603T172521Z.stderr.txt`; reproduced in `/home/kery-qi/yf/radare2/row-validation-output/case-027/runs/20260603T172537Z.stderr.txt`
- Exit code: 1 for both confirming runs, because `UBSAN_OPTIONS=halt_on_error=1`
- Sanitizer kind: UBSan
- Relevant excerpt: `../libr/util/str.c:870:36: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'`
- Relevant stack/source frames: `#0 r_str_append /home/kery-qi/yf/radare2/build/../libr/util/str.c:870`; `#1 main row-validation-output/case-027/pocs/r_str_append_overflow_harness.c:108`

## Reasoning

The target function stores `strlen` results in signed `int` variables at `libr/util/str.c:868-869` and computes the allocation size as `slen + plen + 1` at line 870. With a one-byte existing heap string and a valid string whose length is `INT_MAX`, the first addition attempts `2147483647 + 1`, which is undefined signed integer overflow. UBSan reports exactly this operation in `r_str_append`, and the top stack frame points to the suspected source line. The case is therefore confirmed as a sanitizer-detectable integer overflow in the reported function.

## Limitations

The harness uses Linux `memfd_create` and repeated virtual page mappings to avoid high physical memory use; it assumes a 4096-byte page size. This validates the arithmetic defect in the library API, not a higher-level radare2 command path. The worktree was dirty before this case (`radare2.csv`, `row-validation-output/`, and `libr/anal/d/types-windows.sdb.txt` were untracked), but the confirming code path is in the sanitized shared library built from commit `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`.

## Remediation Hint

Use `size_t` for string lengths and check `plen > SIZE_MAX - slen - 1` before calling `realloc`. Return failure without freeing the caller's original buffer unless that ownership behavior is explicitly required by the API.
