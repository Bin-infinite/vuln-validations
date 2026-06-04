# case-023 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-buffer-overflow in `extl_box_read`
- Reason: A crafted ISO BMFF file with an extended-size `extl` box leaves `ptr->size == 0xffffffff` for the location string. `extl_box_read` truncates that 64-bit size to `u32`, allocates `name_size + 1`, which wraps to a 1-byte allocation under this allocator, then reads `name_size` bytes into that buffer. Running the sanitizer-built `MP4Box` executable reproduces an ASan write overflow in the suspected function.

## Target

- Repository: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Worktree dirty at init: `true`
- Supplied sanitizer artifact path: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- Supplied artifact SHA-256: not applicable, the supplied path is a build directory
- Confirming executable: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/MP4Box`
- Confirming executable SHA-256: `c6a3a2f18c4fffb88753101cb0bf364a2596f7617a0ca8dc4eb23e0856de5a9f`
- Linked library containing target code: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Linked library SHA-256: `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Sanitizer family: ASan evidence observed; the binary also contains UBSan runtime symbols

## Validation Mode

- Mode: executable-poc
- Mode reason: `src/isomedia/box_code_base.c` is compiled into `libgpac.so`, and the provided sanitizer build includes the `MP4Box` executable linked against that same sanitizer-built library. The ISO parser path is reachable by running `MP4Box` on an input file, so confirmation must come from the executable rather than a custom harness.
- Confirming target: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/MP4Box -info inputs/extl_name_size_wrap.mp4`
- Auxiliary harness used: none

## Workspace

- Output directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023`
- Workspace directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023/workspace`
- Build directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023/build`
- PoC directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023/pocs`
- Input directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023/inputs`
- Run directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023/runs`
- Artifact directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023/artifacts`
- Shared read-only artifacts: repository checkout and sanitizer build under `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`

## Case

- ID: `case-023`
- File: `src/isomedia/box_code_base.c`
- Function: `extl_box_read`
- Type: Integer Overflow
- User-provided notes: none

## PoC

- Generator: `/home/kery-qi/yf/gpac/row-validation-output/case-023/pocs/generate_extl_overflow.py`
- Run wrapper: `/home/kery-qi/yf/gpac/row-validation-output/case-023/pocs/run_extl_poc.sh`
- Input: `/home/kery-qi/yf/gpac/row-validation-output/case-023/inputs/extl_name_size_wrap.mp4`
- Input SHA-256: `e4f22a3911f397fd4984a00bed5a645383e64adeff5c83d674f896375021756b`
- Input logical size: `4294967383` bytes
- Input allocated disk blocks: `8` 512-byte blocks, sparse file
- Generator SHA-256: `8325cb717f23c1039a16468a450627d1d0b3c6acfd5116bab3aedca1fd2fd8a2`
- Run wrapper SHA-256: `9a118fcfeeceb0836a98e76541d7cd3b7f147c631ecd6aeebeb7d764a76b1341`
- Exact validator command:

```bash
python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --out /home/kery-qi/yf/gpac/row-validation-output/case-023 \
  --cwd /home/kery-qi/yf/gpac/row-validation-output/case-023 \
  --timeout 10 \
  -- ./pocs/run_extl_poc.sh
```

- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-023`
- Runtime environment: captured by the validator; relevant values include `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, and `LD_LIBRARY_PATH` set by the wrapper to `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- Timeout: 10 seconds

## Evidence

- Run count: 2
- Run logs:
  - `/home/kery-qi/yf/gpac/row-validation-output/case-023/runs/20260603T092458Z.run.json`
  - `/home/kery-qi/yf/gpac/row-validation-output/case-023/runs/20260603T092523Z.run.json`
- Representative stderr: `/home/kery-qi/yf/gpac/row-validation-output/case-023/runs/20260603T092523Z.stderr.txt`
- Exit code: `-6` on both runs
- Timed out: `false` on both runs
- Sanitizer kind: ASan
- Relevant sanitizer excerpt:

```text
ERROR: AddressSanitizer: heap-buffer-overflow
WRITE of size 424 at 0x502000000df1 thread T0
#1 gf_bs_read_data /home/kery-qi/yf/gpac/src/utils/bitstream.c:809:5
#2 extl_box_read /home/kery-qi/yf/gpac/src/isomedia/box_code_base.c:14807:3
0x502000000df1 is located 0 bytes after 1-byte region [0x502000000df0,0x502000000df1)
allocated by thread T0 here:
#1 extl_box_read /home/kery-qi/yf/gpac/src/isomedia/box_code_base.c:14805:26
```

- Top relevant stack frames:
  - `gf_bs_read_data` at `src/utils/bitstream.c:809`
  - `extl_box_read` at `src/isomedia/box_code_base.c:14807`
  - `gf_isom_box_parse_ex` at `src/isomedia/box_funcs.c:353`
  - `gf_isom_box_array_read` at `src/isomedia/box_funcs.c:2061`
  - `trak_box_read` at `src/isomedia/box_code_base.c:7382`
  - `mp4box_main` at `applications/mp4box/mp4box.c:6488`
- Source link: `src/isomedia/box_code_base.c:14789`

## Reasoning

The crafted input uses legal ISO BMFF extended-size box headers to make the `extl` box payload after the full-box header and fixed fields equal to `0xffffffff` bytes. In `extl_box_read`, the residual 64-bit box size is cast to `u32` at line 14800. The allocation at line 14805 uses `name_size + 1`; when `name_size` is `0xffffffff`, this wraps in 32-bit arithmetic before the allocator receives the size. The subsequent `gf_bs_read_data` call at line 14807 writes from the file stream into the undersized allocation.

Both confirming runs execute the supplied sanitizer-built `MP4Box` executable, reach `extl_box_read` through normal ISO box parsing, and abort with the same ASan heap-buffer-overflow. The ASan allocation frame and write frame both point to the suspected function, so the evidence validates this single integer-overflow case.

## Limitations

- The PoC is a sparse file with a large logical size. Copying it with tools that de-sparsify files may consume more disk space.
- The validation demonstrates sanitizer-detectable memory corruption caused by the integer wrap. It does not evaluate non-sanitizer release-build exploitability.
- The supplied binary path was a build directory, so the directory itself has no SHA-256; hashes are recorded for the executable and linked library actually used.

## Remediation Hint

Keep the residual location size in `u64` until validation is complete. Reject `ptr->size` values greater than `UINT32_MAX - 1` or `SIZE_MAX - 1` before allocation, compute the allocation size in `size_t`, and ensure the amount passed to `gf_bs_read_data` cannot exceed the allocated buffer.
