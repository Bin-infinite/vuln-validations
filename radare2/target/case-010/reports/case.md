# case-010 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow
- Reason: A minimal library harness reaches `r_print_format_hexpairs` and reproducibly triggers signed `int` overflow at `libr/util/format.c:971` in `buf[i + j]`.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build
- Binary SHA-256: build directory input; confirming library `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0` SHA-256 `aec607124c7b0b8dc0a5fd16ba4d29c4ee9722970303bb7f20f3a6f5a912aad8`
- Sanitizer family: ASan and UBSan (`b_sanitize=address,undefined`)

## Validation Mode

- Mode: library-harness
- Mode reason: The suspected function is a static helper in `libr/util/format.c`, part of the exported `libr_util` formatting implementation. It is not an executable-only target.
- Confirming target: `/home/kery-qi/yf/radare2/row-validation-output/case-010/build/hexpairs_direct_harness`
- Auxiliary harness used: yes; the public `r_print_format` API was also tested and exposed an earlier dispatcher overflow before the helper could be reached with the same extreme offset.

## Harness Details

- Harness used: `/home/kery-qi/yf/radare2/row-validation-output/case-010/pocs/hexpairs_direct_harness.c`
- Harness necessity: `r_print_format_hexpairs` is `static`, and the exported dispatcher copies `len + 2` bytes before dispatch. Near-`INT_MAX` lengths therefore trigger a separate UBSan finding in `r_print_format` before the `X` helper can be isolated.
- Related library: `libr_util` (`/home/kery-qi/yf/radare2/libr/util/format.c`, sanitized build under `/home/kery-qi/yf/radare2/build/libr/util/`)
- Related library API/entrypoint: direct call to the static internal helper `r_print_format_hexpairs`; auxiliary API run used exported `r_print_format`.
- Harness design rationale: The harness includes the original `format.c` translation unit, creates a sparse readable mapping through `INT_MAX`, and calls the helper with `i = INT_MAX - 1` and `size = 3`. The first two reads are valid, and the third iteration evaluates `i + j` with signed `int` overflow.
- Harness evidence role: confirming evidence for this static library helper.

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-010
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-010/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-010/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-010/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-010/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-010/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-010/artifacts
- Shared read-only artifacts: repository checkout and sanitizer build directory under `/home/kery-qi/yf/radare2/build`

## Case

- ID: case-010
- File: libr/util/format.c
- Function: r_print_format_hexpairs
- Type: Integer Overflow
- Notes: CSV row 10; no extra notes supplied.

## PoC

- Files: `/home/kery-qi/yf/radare2/row-validation-output/case-010/pocs/hexpairs_direct_harness.c`, `/home/kery-qi/yf/radare2/row-validation-output/case-010/pocs/run_hexpairs_direct.sh`, auxiliary `/home/kery-qi/yf/radare2/row-validation-output/case-010/pocs/hexpairs_overflow_harness.c`
- Command: `/home/kery-qi/yf/radare2/row-validation-output/case-010/build/hexpairs_direct_harness`
- Working directory: `/home/kery-qi/yf/radare2/row-validation-output/case-010`
- Environment: ASAN_OPTIONS/UBSAN_OPTIONS/MSAN_OPTIONS/TSAN_OPTIONS/LSAN_OPTIONS captured in run JSON
- Timeout: 20 seconds

## Evidence

- Run log: `/home/kery-qi/yf/radare2/row-validation-output/case-010/runs/20260603T170948Z.stderr.txt`; repeated in `/home/kery-qi/yf/radare2/row-validation-output/case-010/runs/20260603T171007Z.stderr.txt`
- Exit code: 1
- Sanitizer kind: UBSan
- Relevant excerpt: `runtime error: signed integer overflow: 2 + 2147483646 cannot be represented in type 'int'`
- Relevant stack/source frames: `r_print_format_hexpairs /home/kery-qi/yf/radare2/libr/util/format.c:971`; `main /home/kery-qi/yf/radare2/row-validation-output/case-010/pocs/hexpairs_direct_harness.c:22`

## Reasoning

The vulnerable expression is `buf[i + j]` in the `R_PRINT_DOT` branch of `r_print_format_hexpairs`. Both `i` and `j` are signed `int`. When the helper is called with a large existing offset and a multi-byte `X` field, the addition overflows before pointer indexing. UBSan reports the overflow at the suspected function and source line on two consecutive runs.

The auxiliary exported-API harness with format `[2147483646]b[3]X` also shows the same class of boundary problem, but it first triggers `len + 2` signed overflow in `r_print_format` before dispatching. That run is recorded as auxiliary context, not as the confirming result for this CSV row.

## Limitations

The confirming harness calls a static internal helper by including the original translation unit because the public dispatcher reaches a separate integer overflow first for the required near-`INT_MAX` state. This validates the helper's arithmetic defect but does not demonstrate a complete executable-level CLI input. No large input file is stored; the harness uses a sparse anonymous mapping.

## Remediation Hint

Use checked arithmetic or widen `i`/`j` to `size_t` before adding, and reject sizes or offsets where `i + j` would exceed the available buffer length. The formatter should also pass and enforce an explicit remaining-buffer length for `X` arrays.
