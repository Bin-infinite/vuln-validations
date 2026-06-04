# case-026 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer detected leaked OD command allocations during OD sample readback.
- Reason: A crafted MP4 OD track reaches `Media_RewriteODFrame`; the ESDUpdate rewrite path allocates a replacement command, then exits through `err_exit` after `GetESDForTime()` fails for an `mpod` reference to an existing track without a usable sample description. LSan reports leaked allocations with stack frames in `src/isomedia/media_odf.c`.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc (sanitizer build directory supplied by orchestrator)
- Confirming library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Binary SHA-256: libgpac.so.16.16.0 = 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84; MP4Box = c6a3a2f18c4fffb88753101cb0bf364a2596f7617a0ca8dc4eb23e0856de5a9f
- Sanitizer family: ASan+UBSan build with LeakSanitizer enabled for confirming runs

## Validation Mode

- Mode: library-harness
- Mode reason: `Media_RewriteODFrame` is compiled into the sanitizer `libgpac.so` and is reached from the public ISO media API `gf_isom_get_sample()`. The supplied target path is a sanitizer build directory, not a single executable, and the validating target is the library API.
- Confirming target: /home/kery-qi/yf/gpac/row-validation-output/case-026/build/media_rewrite_odf_leak_poc linked against /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Auxiliary harness used: no; the harness is the confirming library-level PoC.

## Harness Details

- Harness used: yes
- Harness necessity: The suspected function is an internal libgpac helper. The harness uses public libgpac APIs to create a minimal MP4 and then call `gf_isom_get_sample()`, which is the stable library entrypoint that dispatches to `Media_RewriteODFrame`.
- Related library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library API/entrypoint: `gf_isom_open()`, `gf_isom_get_sample()`, and OD sample readback through `Media_GetSample()` -> `Media_RewriteODFrame()`.
- Harness design rationale: `make` mode creates an OD track whose ESDUpdate contains an `ES_ID_Ref` mapped through `mpod` to an existing visual track with no sample description. `read` mode opens only that generated file and requests the OD sample, causing `GetESDForTime()` to fail after the ESDUpdate rewrite command has been allocated.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-026
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-026/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-026/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-026/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-026/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-026/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-026/artifacts
- Shared read-only artifacts: sanitizer build under /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc

## Case

- ID: case-026
- File: src/isomedia/media_odf.c
- Function: Media_RewriteODFrame
- Type: Memory Leak
- Notes: CSV row 26 JSON supplied by orchestrator: `{"file":"src/isomedia/media_odf.c","function":"Media_RewriteODFrame","id":"case-026","type":"Memory Leak"}`

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-026/pocs/media_rewrite_odf_leak_poc.c; /home/kery-qi/yf/gpac/row-validation-output/case-026/build/media_rewrite_odf_leak_poc; /home/kery-qi/yf/gpac/row-validation-output/case-026/inputs/media_rewrite_odf_leak.mp4
- Input SHA-256: media_rewrite_odf_leak.mp4 = 0ae3d868ad568b23f70145f5928402e71c4d3dea7ed20f4306848bc8d22b0063
- Harness SHA-256: media_rewrite_odf_leak_poc = 3087723721f6fe7076dd7e297b9d80bf75febd0404e48f92812dd9b05ae61015
- Generator command: `/home/kery-qi/yf/gpac/row-validation-output/case-026/build/media_rewrite_odf_leak_poc make /home/kery-qi/yf/gpac/row-validation-output/case-026/inputs/media_rewrite_odf_leak.mp4`
- Confirming command: `/home/kery-qi/yf/gpac/row-validation-output/case-026/build/media_rewrite_odf_leak_poc read /home/kery-qi/yf/gpac/row-validation-output/case-026/inputs/media_rewrite_odf_leak.mp4`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-026
- Environment: confirming run JSONs set `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1`, `LSAN_OPTIONS=detect_leaks=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `MSAN_OPTIONS=halt_on_error=1:symbolize=1`, and `TSAN_OPTIONS=halt_on_error=1`.
- Timeout: 20 seconds

## Evidence

- Run log: /home/kery-qi/yf/gpac/row-validation-output/case-026/runs/20260603T094037Z.stderr.txt
- Run JSON: /home/kery-qi/yf/gpac/row-validation-output/case-026/runs/20260603T094037Z.run.json
- Exit code: -6
- Sanitizer kind: LSan (reported by ASan runtime)
- Run count: 3 captured runs total; 2 confirming LSan readback runs reproduced the leak.
- Relevant excerpt:

```text
od_track=2 sample_count=1
gf_isom_get_sample failed as expected: Bad Parameter
ERROR: LeakSanitizer: detected memory leaks
Direct leak of 16 byte(s) allocated from:
  gf_odf_new_esd_update src/odf/odf_command.c:299
  gf_odf_com_new src/odf/odf_codec.c:219
  Media_RewriteODFrame src/isomedia/media_odf.c:160
  Media_GetSample src/isomedia/media.c:696
  gf_isom_get_sample_ex src/isomedia/isom_read.c:1966
SUMMARY: AddressSanitizer: 148 byte(s) leaked in 6 allocation(s).
```

- Relevant stack/source frames: `Media_RewriteODFrame` allocates `esdU2` at /home/kery-qi/yf/gpac/src/isomedia/media_odf.c:160; it is reached from /home/kery-qi/yf/gpac/src/isomedia/media.c:696 and /home/kery-qi/yf/gpac/src/isomedia/isom_read.c:1966. The decoded input command allocation from /home/kery-qi/yf/gpac/src/odf/odf_command.c:299 is also leaked after the same error exit.
- Suspected source: /home/kery-qi/yf/gpac/src/isomedia/media_odf.c:158

## Reasoning

The crafted file is an MP4 parsed locally through libgpac. The OD sample contains an ESDUpdate with an `ES_ID_Ref`; when `gf_isom_get_sample()` reads the OD track, `Media_GetSample()` calls `Media_RewriteODFrame()`. Inside the ESDUpdate branch, `Media_RewriteODFrame()` allocates `esdU2` and then calls `GetESDForTime()` for the referenced track. Because the referenced track exists but has no usable sample description, `GetESDForTime()` returns `GF_BAD_PARAM`, taking the `goto err_exit` path before `esdU` and `esdU2` are destroyed. LeakSanitizer reports both the replacement command allocation at `media_odf.c:160` and the decoded input command allocation from the same `Media_RewriteODFrame()` invocation.

This validates the reported memory leak in `Media_RewriteODFrame` with source-linked sanitizer evidence.

## Limitations

The confirming PoC is a library harness rather than an MP4Box command-line run. This is appropriate for this case because the target code lives in `libgpac.so` and the harness uses public libgpac APIs rather than calling `Media_RewriteODFrame()` directly. The PoC focuses on the ESDUpdate error path; other error paths in the same function were not exhaustively tested.

## Remediation Hint

On every error exit after a command is removed from `ODdecode`, release the current input command and any newly allocated output command before jumping to `err_exit`. For the ESDUpdate branch, free `esdU` and `esdU2` when `GetESDForTime()` or later additions fail, or restructure branch cleanup so both command pointers are owned by a common cleanup block.
