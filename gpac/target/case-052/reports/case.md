# case-052 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-buffer-overflow in `gf_bs_write_data` at `src/utils/bitstream.c:1184`
- Reason: A public-API harness constructs a dynamic write bitstream with a declared size of `2^32 + 1`; the constructor truncates the allocation size to one byte while preserving the 64-bit logical size, and `gf_bs_write_data` then writes 16 bytes through the undersized allocation.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: not applicable; supplied sanitizer binary path is a directory
- Sanitized library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Sanitized library SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Sanitizer family: ASan and UBSan, from `build/sanitizer/config.mak` flags `-fsanitize=address,undefined`

## Validation Mode

- Mode: library-harness
- Mode reason: `gf_bs_write_data` is exported by `libgpac` as a library bitstream API, and the supplied artifact directory contains the sanitizer-built shared library plus GPAC executables. The suspected function is not a standalone executable input parser, so the confirming path links a minimal harness against the sanitizer-built `libgpac.so`.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Auxiliary harness used: no; the harness is the confirming evidence for this library API case

## Harness Details

- Harness used: yes
- Harness necessity: The vulnerable code is a library routine that requires a caller-created `GF_BitStream`; no executable-level input surface was identified for directly controlling this exact oversized `BufferSize` boundary.
- Related library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library API/entrypoint: `gf_bs_new(NULL, declared_size, GF_BITSTREAM_WRITE)` followed by `gf_bs_write_data(bs, payload, sizeof(payload))`
- Harness design rationale: The harness uses only public bitstream APIs, chooses `declared_size = 2^32 + 1` to trigger the `u64` to `u32` allocation-size truncation in `gf_bs_new`, then writes 16 bytes so `gf_bs_write_data` reaches the aligned dynamic-buffer `memcpy` without reallocating.
- Harness evidence role: confirming evidence

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-052
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-052/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-052/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-052/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-052/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-052/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-052/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0 and headers under /home/kery-qi/yf/gpac/include

## Case

- ID: case-052
- File: src/utils/bitstream.c
- Function: gf_bs_write_data
- Type: Integer Overflow
- Notes: CSV row 52 supplied no extra notes beyond file, function, id, and type.

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-052/pocs/gf_bs_write_data_overflow.c and /home/kery-qi/yf/gpac/row-validation-output/case-052/pocs/run_gf_bs_write_data_overflow.sh
- PoC source SHA-256: a14b10f5affe64b627402ccab4ec2bea9081244a1e4e585a8de509c50ef6c5da
- Run script SHA-256: 8d828e63017ee3c69ddde499caff0c259d0e27caed9c3ae6bd1512996de0daf6
- Harness binary: /home/kery-qi/yf/gpac/row-validation-output/case-052/build/gf_bs_write_data_overflow
- Harness binary SHA-256: 7487376ceabd47c3c1380d8eb007b527aa1a6e441f2570168ad1adcd1fccc1e1
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-052 --cwd /home/kery-qi/yf/gpac/row-validation-output/case-052 --timeout 20 -- /home/kery-qi/yf/gpac/row-validation-output/case-052/pocs/run_gf_bs_write_data_overflow.sh`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-052
- Environment: validator defaults captured in run JSON: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `LSAN_OPTIONS=detect_leaks=0`, `MSAN_OPTIONS=halt_on_error=1:symbolize=1`, `TSAN_OPTIONS=halt_on_error=1`
- Timeout: 20 seconds

## Evidence

- Run count: 4 captured runs total; the first fixed a compile configuration issue, the second showed the initial `2^32` one-byte write did not exceed allocator padding, and the final two runs reproduced the sanitizer finding.
- Confirming run logs: /home/kery-qi/yf/gpac/row-validation-output/case-052/runs/20260603T101955Z.run.json and /home/kery-qi/yf/gpac/row-validation-output/case-052/runs/20260603T102015Z.run.json
- Exit code: 134 for both confirming runs
- Sanitizer kind: ASan
- Relevant excerpt: `ERROR: AddressSanitizer: heap-buffer-overflow`, `WRITE of size 16`, and the target address is immediately after a 1-byte heap region.
- Relevant stack/source frames: `gf_bs_write_data /home/kery-qi/yf/gpac/src/utils/bitstream.c:1184:4`; caller `main /home/kery-qi/yf/gpac/row-validation-output/case-052/pocs/gf_bs_write_data_overflow.c:19:12`; allocation `gf_bs_new /home/kery-qi/yf/gpac/src/utils/bitstream.c:164:29`.
- Source link: `src/utils/bitstream.c:164` allocates `((u32) tmp->size)` bytes after preserving a 64-bit `tmp->size`; `src/utils/bitstream.c:1170-1184` trusts that preserved size before copying into `bs->original`.

## Reasoning

The case is confirmed. The vulnerability is sanitizer-capturable because the integer truncation of the requested buffer size produces an undersized heap allocation, and the later write reaches a deterministic ASan heap-buffer-overflow in the suspected function. The evidence ties the overflow to `gf_bs_write_data` because both confirming ASan stacks stop at the function's aligned dynamic-buffer `memcpy` on line 1184. The allocation stack also explains the integer boundary condition: a `u64` size of `2^32 + 1` becomes a 1-byte allocation through `(u32) tmp->size`, while the bitstream object still records the much larger logical capacity and skips reallocation before the write.

## Limitations

This validation uses a library harness rather than a GPAC executable invocation because the vulnerable API boundary is the caller-supplied `BufferSize` to `gf_bs_new` plus a subsequent `gf_bs_write_data` call. I did not identify a sanitizer-built executable path that gives external input direct control over that exact library API argument. The first two captured runs are setup/minimization attempts and are not counted as confirming evidence.

## Remediation Hint

Reject or cap dynamic write buffer sizes above `UINT32_MAX`, allocate using checked `size_t` arithmetic instead of truncating `u64` to `u32`, and make `gf_bs_write_data` validate the real allocated capacity before trusting `bs->size`.
