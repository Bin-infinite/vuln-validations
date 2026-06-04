# case-007 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported member access within a null `GF_VPConfig` pointer.
- Reason: A sanitizer-built `gpac` executable run reaches `cenc_encrypt_packet`, which passes a null VP9 config pointer to `gf_vp9_parse_sample`; UBSan reports the null member access in the immediate callee with `cenc_encrypt_packet` in the stack.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Confirming executable: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Binary SHA-256: directory input; confirming executable SHA-256 `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- Shared library SHA-256: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0 `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Sanitizer family: UBSan

## Validation Mode

- Mode: executable-poc
- Mode reason: `src/filters/encrypt_cenc_isma.c` is compiled into the GPAC filter implementation loaded by the sanitizer-built `gpac` executable; the vulnerable path is reachable through the explicit `cecrypt` filter.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Auxiliary harness used: none

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-007
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-007/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-007/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-007/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-007/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-007/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-007/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc

## Case

- ID: case-007
- File: src/filters/encrypt_cenc_isma.c
- Function: cenc_encrypt_packet
- Type: Null Pointer Dereference
- Notes: CSV row 7 from /home/kery-qi/yf/gpac/gpac.csv

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-007/inputs/vp9-cenc-drm.xml; /home/kery-qi/yf/gpac/row-validation-output/case-007/pocs/run_vp9_null_config.sh
- Input SHA-256: `899ed87ea8327f0f9c75b4d243870642502336312340c73246b681a77fc80ff7`
- Run script SHA-256: `2b1ddd83909238511f210aa5217503a70816c1c76a5873175c61ae8aaf2b6ac5`
- Command: `/home/kery-qi/yf/gpac/row-validation-output/case-007/pocs/run_vp9_null_config.sh`
- Effective executable command: `LD_LIBRARY_PATH=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac "fin:src=null:pck=0x00000000:ptime=1/1000:#CodecID=vp9:#StreamType=Visual" "cecrypt:cfile=/home/kery-qi/yf/gpac/row-validation-output/case-007/inputs/vp9-cenc-drm.xml" -o null`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-007
- Environment: helper-provided `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `MSAN_OPTIONS=halt_on_error=1:symbolize=1`, `TSAN_OPTIONS=halt_on_error=1`, `LSAN_OPTIONS=detect_leaks=0`; run script sets `LD_LIBRARY_PATH=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- Timeout: 10 seconds

## Evidence

- Run log: /home/kery-qi/yf/gpac/row-validation-output/case-007/runs/20260603T031107Z.stderr.txt
- Run JSON: /home/kery-qi/yf/gpac/row-validation-output/case-007/runs/20260603T031107Z.run.json
- Repeat run log: /home/kery-qi/yf/gpac/row-validation-output/case-007/runs/20260603T031141Z.stderr.txt
- Repeat run JSON: /home/kery-qi/yf/gpac/row-validation-output/case-007/runs/20260603T031141Z.run.json
- Exit code: -6 in both captured runs
- Sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/gpac/src/media_tools/av_parsers.c:2279:11: runtime error: member access within null pointer of type 'GF_VPConfig'`
- Relevant stack/source frames: `gf_vp9_parse_sample` at `src/media_tools/av_parsers.c:2279`; `cenc_encrypt_packet` at `src/filters/encrypt_cenc_isma.c:1982`; `cenc_process` at `src/filters/encrypt_cenc_isma.c:2756`; `cenc_enc_process` at `src/filters/encrypt_cenc_isma.c:2792`; `gpac_main` at `applications/gpac/gpac.c:1585`
- Captured runs: 2 helper-managed executable runs, both sanitizer-detected

## Reasoning

The PoC uses GPAC's executable filter pipeline, not a custom harness. `fin` injects one four-byte VP9 visual packet with no `DecoderConfig` PID property, `cecrypt` loads a valid CENC DRM file, and `fout` discards output. During configuration, `cenc_enc_configure` selects `CENC_VPX` for `GF_CODECID_VP9` and allocates `vpx_frame_sizes` and `av1_vpx_ranges`, but it only initializes `cstr->vp9_cfg` when a decoder config property exists (`src/filters/encrypt_cenc_isma.c:899-904`). With no decoder config, processing continues with `use_subsamples` enabled.

When the packet is processed, `cenc_process` obtains non-null packet data and calls `cenc_encrypt_packet` (`src/filters/encrypt_cenc_isma.c:2557-2570` and `:2756`). In the `CENC_VPX` branch, `cenc_encrypt_packet` calls `gf_vp9_parse_sample(ctx->bs_r, cstr->vp9_cfg, ...)` at `src/filters/encrypt_cenc_isma.c:1982`. Since `cstr->vp9_cfg` was left null, the immediate callee dereferences it at `src/media_tools/av_parsers.c:2279`, and UBSan reports the null member access. The repeated helper run produced the same sanitizer report and stack, validating the CSV-row hypothesis against the sanitizer-built executable.

## Limitations

The confirming input is a synthetic GPAC filter packet rather than a demuxed VP9 media file. This is acceptable for executable-mode validation because it uses the shipped `gpac` executable and public filter CLI, but it does not prove which real-world containers omit the VP9 decoder configuration while reaching the same filter state. The original binary argument is a directory, so the report records the actual confirming executable inside that directory.

## Remediation Hint

In the VP8/VP9 CENC path, either allocate `cstr->vp9_cfg` whenever `cstr->cenc_codec` is `CENC_VPX`, or reject/enforce missing decoder configuration before `cenc_encrypt_packet` can call `gf_vp9_parse_sample` with a null config pointer.
