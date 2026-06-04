# case-028 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reported leaked allocations on the `Media_ParseODFrame` path in two confirming runs.
- Reason: A fault-injected allocation failure at `src/isomedia/media_odf.c:312` makes `Media_ParseODFrame` return `GF_OUT_OF_MEM` at line 313 instead of using `err_exit`, so objects allocated earlier in the same function are not released.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: true
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: null because the user-provided binary path is a directory
- Confirming library artifact: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Confirming library SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Sanitizer family: ASan build with LeakSanitizer enabled for this case

## Validation Mode

- Mode: library-harness
- Mode reason: `Media_ParseODFrame` is internal code in `libgpac` and is reached from the exported ISO media write API `gf_isom_add_sample`; the supplied target path contains the sanitizer-built `libgpac` shared library plus GPAC executables.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0 loaded by /home/kery-qi/yf/gpac/row-validation-output/case-028/build/media_odf_harness
- Auxiliary harness used: yes, as the confirming harness for the library API path; no executable-contained confirmation was used or required for this library case.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-028
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-028/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-028/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-028/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-028/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-028/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-028/artifacts
- Shared read-only artifacts: sanitizer build directory /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc

## Case

- ID: case-028
- File: src/isomedia/media_odf.c
- Function: Media_ParseODFrame
- Type: Memory Leak
- Notes: CSV row 28 from /home/kery-qi/yf/gpac/gpac.csv

## PoC

- Files:
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/pocs/media_odf_harness.c
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/pocs/fail_gf_malloc.c
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/pocs/run_case.sh
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/build/media_odf_harness
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/build/fail_gf_malloc.so
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/inputs/od_update_au.bin
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/inputs/media_odf_poc.mp4
- Input hashes:
  - od_update_au.bin SHA-256: 41b46302fdd73333ce25cba296b2705e0b48dff5bd68a70da26a282e0032f7cb
  - media_odf_poc.mp4 SHA-256: b132830c9c8f2e61b782db6e0d1de8589c193ad1a0148e31c9827b086ecbe924
- Build command:

```sh
cc -g -O0 -fsanitize=address,undefined -DGPAC_HAVE_CONFIG_H \
  -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include -I/home/kery-qi/yf/gpac \
  -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc \
  -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc \
  -o /home/kery-qi/yf/gpac/row-validation-output/case-028/build/media_odf_harness \
  /home/kery-qi/yf/gpac/row-validation-output/case-028/pocs/media_odf_harness.c \
  -lgpac -lm -lz -lssl -lcrypto -lpng16 -ljpeg

cc -shared -fPIC -O0 -g -fno-omit-frame-pointer \
  -o /home/kery-qi/yf/gpac/row-validation-output/case-028/build/fail_gf_malloc.so \
  /home/kery-qi/yf/gpac/row-validation-output/case-028/pocs/fail_gf_malloc.c -ldl
```

- Command:

```sh
ASAN_OPTIONS=fast_unwind_on_malloc=0:malloc_context_size=30 \
python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --out /home/kery-qi/yf/gpac/row-validation-output/case-028 \
  --cwd /home/kery-qi/yf/gpac/row-validation-output/case-028 \
  --timeout 20 --enable-leaks -- \
  /home/kery-qi/yf/gpac/row-validation-output/case-028/pocs/run_case.sh
```

- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-028
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1:fast_unwind_on_malloc=0:malloc_context_size=30`, `LSAN_OPTIONS=detect_leaks=1`, `LD_LIBRARY_PATH=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`, `LD_PRELOAD=<libasan>:/home/kery-qi/yf/gpac/row-validation-output/case-028/build/fail_gf_malloc.so`, `GPAC_FAIL_CALLER_OFFSET=0x10f6fff`
- Timeout: 20 seconds

## Evidence

- Run log: /home/kery-qi/yf/gpac/row-validation-output/case-028/runs/20260603T082338Z.stderr.txt
- Repeat run log: /home/kery-qi/yf/gpac/row-validation-output/case-028/runs/20260603T082407Z.stderr.txt
- Run JSONs:
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/runs/20260603T082338Z.run.json
  - /home/kery-qi/yf/gpac/row-validation-output/case-028/runs/20260603T082407Z.run.json
- Exit code: -6 in both confirming runs because LeakSanitizer aborts after reporting leaks.
- Sanitizer kind: LSan, classified by the helper as ASan and LSan.
- Relevant excerpt: `forced gf_malloc failure in Media_ParseODFrame`; `gf_isom_add_sample returned -2`; `ERROR: LeakSanitizer: detected memory leaks`; `SUMMARY: AddressSanitizer: 544 byte(s) leaked in 20 allocation(s).`
- Relevant stack/source frames:
  - `gf_odf_desc_copy` -> `Media_ParseODFrame` at `src/isomedia/media_odf.c:309` -> `gf_isom_add_sample` at `src/isomedia/isom_write.c:1173` -> PoC harness at `media_odf_harness.c:130`
  - `gf_odf_codec_new` -> `Media_ParseODFrame` at `src/isomedia/media_odf.c:275` and `src/isomedia/media_odf.c:277` -> `gf_isom_add_sample`
  - `gf_odf_codec_decode` -> `Media_ParseODFrame` at `src/isomedia/media_odf.c:282` -> `gf_isom_add_sample`
  - `gf_odf_com_new` -> `Media_ParseODFrame` at `src/isomedia/media_odf.c:295` -> `gf_isom_add_sample`

## Reasoning

The harness creates a valid MP4 OD track through public GPAC APIs and calls `gf_isom_add_sample`. For OD tracks, `gf_isom_add_sample` calls `Media_ParseODFrame` at `src/isomedia/isom_write.c:1173`. The sample contains an OD update command with an object descriptor, so `Media_ParseODFrame` allocates `ODencode`, `ODdecode`, decodes the AU, creates `odU2`, copies the descriptor, and then attempts to allocate `GF_IsomObjectDescriptor`.

The preload library forces only that in-function allocation to fail by matching the return address for the `gf_malloc(sizeof(GF_IsomObjectDescriptor))` call. Source line `src/isomedia/media_odf.c:313` returns `GF_OUT_OF_MEM` directly when that allocation is null. This bypasses the `err_exit` cleanup that would delete `ODencode` and `ODdecode`, and also skips cleanup for the decoded/copied OD command state. LeakSanitizer reports the leaked allocations with stacks through `Media_ParseODFrame`, and the same diagnostic was reproduced in two consecutive confirming runs.

## Limitations

This validation exercises an out-of-memory error path using deterministic local fault injection. It does not show a leak in the normal successful OD sample rewrite path. The initial captured run `20260603T082216Z` was a setup run that exposed ASan runtime preload ordering; it was fixed by preloading `libasan` before the fault-injection library. The two later confirming runs provide the verdict evidence.

## Remediation Hint

Route allocation failures in `Media_ParseODFrame` through cleanup instead of returning directly. In particular, initialize owned pointers to null, change the direct `return GF_OUT_OF_MEM` branches after `ODdecode`, `isom_od`, and related allocations to set `e = GF_OUT_OF_MEM; goto err_exit;`, and free any per-command objects already created before leaving the loop.
