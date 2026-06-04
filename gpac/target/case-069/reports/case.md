# case-069 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-buffer-overflow in `mhasmx_process` at `src/filters/rewrite_mhas.c:199`
- Reason: a 32-bit addition in the MPHA rewrite path wraps `size = pck_size + hdr_size`, causing a 3-byte output packet allocation followed by a copy of `0xFFFFFFFE` bytes.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary/build directory: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Main executable SHA-256: `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229` (`gpac`)
- Library SHA-256: `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84` (`libgpac.so.16.16.0`)
- Target object SHA-256: `f93022b7db261dfdf4100f73415c3a3bfce11c7ad404caecb1821f5c4076fa26` (`build/sanitizer/src/filters/rewrite_mhas.o`)
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer (`-fsanitize=address,undefined`)

## Validation Mode

- Mode: library-harness
- Mode reason: `rewrite_mhas.c` is GPAC filter library code built into `libgpac.so`; the supplied sanitizer target is the build output directory, not only a single executable. The harness links the sanitizer-built `rewrite_mhas.o` object and calls `mhasmx_process`.
- Confirming target: `/home/kery-qi/yf/gpac/row-validation-output/case-069/build/mhasmx_overflow_harness`
- Auxiliary harness used: no; the harness is the confirming artifact for this library-code case.

## Harness Details

- Harness used: `/home/kery-qi/yf/gpac/row-validation-output/case-069/pocs/mhasmx_overflow_harness.c`
- Harness necessity: reaching a near-`UINT32_MAX` MPHA packet through ordinary file input would require a multi-gigabyte packet and unrelated GPAC CLI startup paths trigger pre-existing UBSan diagnostics before useful target evidence. The harness isolates the filter packet contract while preserving the sanitizer-built target object.
- Related library: GPAC `libgpac` filter library, specifically `build/sanitizer/src/filters/rewrite_mhas.o`.
- Related library API/entrypoint: internal filter process callback `mhasmx_process(GF_Filter *)`, registered by the `ufmhas` filter.
- Harness design rationale: the harness provides a minimal `GF_MHASMxCtx` in MPHA mode, stubs only the packet/filter plumbing used by this callback, maps a readable `0xFFFFFFFE`-byte source range, and returns that size from `gf_filter_pck_get_data`. This drives the original code to compute `hdr_size = 5`, wrap `size` to `3`, allocate a 3-byte output packet, and copy the large input at `output + hdr_size`.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-069
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-069/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-069/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-069/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-069/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-069/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-069/artifacts
- Shared read-only artifacts: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`, `/home/kery-qi/yf/gpac/build/sanitizer/src/filters/rewrite_mhas.o`

## Case

- ID: case-069
- File: src/filters/rewrite_mhas.c
- Function: mhasmx_process
- Type: Integer Overflow
- Notes: CSV row supplied only `file`, `function`, `id`, and `type`.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-069/pocs/mhasmx_overflow_harness.c`, `/home/kery-qi/yf/gpac/row-validation-output/case-069/pocs/run_harness.sh`, `/home/kery-qi/yf/gpac/row-validation-output/case-069/build/mhasmx_overflow_harness`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-069 --cwd /home/kery-qi/yf/gpac/row-validation-output/case-069 --timeout 10 -- /home/kery-qi/yf/gpac/row-validation-output/case-069/build/mhasmx_overflow_harness`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-069`
- Environment: ASAN_OPTIONS/UBSAN_OPTIONS/MSAN_OPTIONS/TSAN_OPTIONS/LSAN_OPTIONS captured in run JSON
- Timeout: 10 seconds

## Evidence

- Run logs: `/home/kery-qi/yf/gpac/row-validation-output/case-069/runs/20260603T111823Z.stderr.txt`, `/home/kery-qi/yf/gpac/row-validation-output/case-069/runs/20260603T111902Z.stderr.txt`
- Exit code: `-6` on both confirming runs
- Sanitizer kind: ASan
- Relevant excerpt: `allocated output packet size=3`; `ERROR: AddressSanitizer: heap-buffer-overflow`; `WRITE of size 4294967294`; `0x5020000001f5 is located 2 bytes after 3-byte region`.
- Relevant stack/source frames: `mhasmx_process /home/kery-qi/yf/gpac/src/filters/rewrite_mhas.c:199:3`; allocation via `mhasmx_process /home/kery-qi/yf/gpac/src/filters/rewrite_mhas.c:167:13`; harness frame `/home/kery-qi/yf/gpac/row-validation-output/case-069/pocs/mhasmx_overflow_harness.c:151:15`.

## Reasoning

In the MPHA branch, `pck_size` and `hdr_size` are both `u32`. For a full-block input packet with `pck_size = 0xFFFFFFFE`, the code adds an extended MHAS frame header of 5 bytes. The expression at line 166 wraps modulo 2^32 to `3`, so line 167 allocates only 3 bytes. The subsequent `memcpy(output + hdr_size, data, pck_size)` at line 199 writes `0xFFFFFFFE` bytes starting two bytes beyond the allocation. ASan reports the heap-buffer-overflow at the suspected function and shows the wrapped allocation in the same function, validating the CSV row's integer-overflow hypothesis.

I also attempted an executable-level GPAC CLI path using `fin` packet injection into `ufmhas`, but the sanitizer build reports unrelated UBSan function/nullability issues in CLI/file-filter initialization before reliable target evidence can be captured. Those baseline diagnostics are not used as confirmation.

## Limitations

The confirming harness uses stubs for GPAC filter packet plumbing rather than a full filter session. This is appropriate for the library validation mode and calls the original sanitizer-built `rewrite_mhas.o`, but it does not demonstrate a small real-world file that reaches a multi-gigabyte packet through the CLI. The direct unsigned wrap is not reported by UBSan because the build uses `-fsanitize=address,undefined`, not an unsigned-integer-overflow sanitizer; ASan confirms the memory safety consequence.

## Remediation Hint

Promote the size calculation to a checked 64-bit path before allocation. Reject packets or decoder configs when `pck_size + hdr_size` exceeds `UINT32_MAX` or the allocator/API maximum, and only perform header writes and payload copy after the checked size is accepted.
