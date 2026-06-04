# case-002 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reports undefined behavior in `r_read_at_le64` at `libr/include/r_endian.h:223`.
- Reason: Passing a null base pointer with a nonzero offset reaches the suspected helper and UBSan deterministically reports `applying non-zero offset 1 to null pointer` at the pointer arithmetic inside the function.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build
- Binary SHA-256: N/A for the provided build directory. Representative executable `/home/kery-qi/yf/radare2/build/binr/radare2/radare2` SHA-256: `ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8`. Confirming harness SHA-256: `29d735a99dadb92ba7c8afd9ca1b85a1132b6032cb0bd6115cd09e0d96b007ce`.
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer. The build compile database contains `-fsanitize=address,undefined`; the confirming diagnostic is UBSan.

## Validation Mode

- Mode: library-harness
- Mode reason: `r_read_at_le64` is a public `static inline` helper in `libr/include/r_endian.h`. It is header/library API code, not a standalone executable input parser with a stable CLI surface for this single helper.
- Confirming target: `/home/kery-qi/yf/radare2/row-validation-output/case-002/build/r_read_at_le64_null_harness`
- Auxiliary harness used: no. The harness is the confirming target for this library/header API case.

## Harness Details

- Harness used: yes, `/home/kery-qi/yf/radare2/row-validation-output/case-002/pocs/r_read_at_le64_null_harness.c`
- Harness necessity: the suspected function is an inline public helper. A small caller is required to instantiate and instrument the inline code under UBSan.
- Related library: radare2 public include/library API, specifically `libr/include/r_endian.h` as consumed by libr components.
- Related library API/entrypoint: `r_read_at_le64(const void *src, size_t offset)`
- Harness design rationale: the harness calls `r_read_at_le64(NULL, 1)` through a noinline wrapper. Offset `1` keeps the input minimal while forcing the exact pointer arithmetic expression `((const ut8*)src) + offset` to operate on a null base.
- Harness evidence role: confirming evidence for this library-harness validation mode.

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-002
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-002/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-002/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-002/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-002/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-002/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-002/artifacts
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/radare2`; sanitized build directory `/home/kery-qi/yf/radare2/build`.

## Case

- ID: case-002
- File: libr/include/r_endian.h
- Function: r_read_at_le64
- Type: Null Pointer Dereference
- Notes: CSV row 2 from `/home/kery-qi/yf/radare2/radare2.csv`.

## PoC

- Files:
  - Harness source: `/home/kery-qi/yf/radare2/row-validation-output/case-002/pocs/r_read_at_le64_null_harness.c`
  - Harness binary: `/home/kery-qi/yf/radare2/row-validation-output/case-002/build/r_read_at_le64_null_harness`
- Build command: `clang -I/home/kery-qi/yf/radare2/libr/include -I/home/kery-qi/yf/radare2/build -fdiagnostics-color=always -fsanitize=address,undefined -fno-omit-frame-pointer -g -O1 /home/kery-qi/yf/radare2/row-validation-output/case-002/pocs/r_read_at_le64_null_harness.c -o /home/kery-qi/yf/radare2/row-validation-output/case-002/build/r_read_at_le64_null_harness`
- Run command: `/home/kery-qi/yf/radare2/row-validation-output/case-002/build/r_read_at_le64_null_harness 1`
- Working directory: `/home/kery-qi/yf/radare2/row-validation-output/case-002`
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`; `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`; other sanitizer defaults captured in run JSON.
- Timeout: 10 seconds

## Evidence

- Run logs:
  - `/home/kery-qi/yf/radare2/row-validation-output/case-002/runs/20260603T165901Z.stderr.txt`
  - `/home/kery-qi/yf/radare2/row-validation-output/case-002/runs/20260603T165917Z.stderr.txt`
- Exit code: `-6` for both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/radare2/libr/include/r_endian.h:223:35: runtime error: applying non-zero offset 1 to null pointer`
- Relevant stack/source frames:
  - `r_read_at_le64` at `/home/kery-qi/yf/radare2/libr/include/r_endian.h:223:35`
  - `call_r_read_at_le64` at `/home/kery-qi/yf/radare2/row-validation-output/case-002/pocs/r_read_at_le64_null_harness.c:8:9`
  - `main` at `/home/kery-qi/yf/radare2/row-validation-output/case-002/pocs/r_read_at_le64_null_harness.c:14:15`
- Source link: `/home/kery-qi/yf/radare2/libr/include/r_endian.h:222` defines `r_read_at_le64`; line 223 computes `((const ut8*)src) + offset`.

## Reasoning

The case is confirmed. `r_read_at_le64` does not check `src` before computing `((const ut8*)src) + offset`. With `src == NULL` and `offset == 1`, UBSan reports null-pointer undefined behavior exactly at the suspected function and source line. The report reproduced twice with the same sanitizer finding and stack shape. Although the CSV type says "Null Pointer Dereference", the sanitizer stops at the earlier null-pointer arithmetic that leads into the later read path; this is the concrete sanitizer-captured null-pointer defect in the suspected helper.

## Limitations

- The provided binary argument is a build directory, so there is no single SHA-256 for `/home/kery-qi/yf/radare2/build`; hashes for a representative built executable and the confirming harness are recorded above.
- This validates the public inline helper as library/header API code, not a particular radare2 CLI workflow.
- The observed sanitizer is UBSan null-pointer arithmetic, not an ASan null load, because UBSan halts before the later read occurs.

## Remediation Hint

Add a null check in `r_read_at_le64` before pointer arithmetic, matching the defensive pattern used by nearby `r_read_at_le16` and `r_read_at_le32`, for example returning `UT64_MAX` when `src` is null.
