# case-024 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported member access within a null pointer of type `AVC_PPS`.
- Reason: A crafted MP4 with an explicit SVC configuration and a malformed SVC slice was imported with sanitizer-built `MP4Box`. The diagnostic points directly to `gf_media_split_svc` at `src/media_tools/isom_tools.c:1881`, where `avc_state->s_info.pps` is dereferenced without checking that the SVC slice parser populated it.

## Target

- Repository: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Worktree dirty at init: True
- Binary directory provided by orchestrator: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- Confirming executable: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/MP4Box`
- Confirming executable SHA-256: `c6a3a2f18c4fffb88753101cb0bf364a2596f7617a0ca8dc4eb23e0856de5a9f`
- Linked library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Linked library SHA-256: `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Sanitizer family: UBSan

## Validation Mode

- Mode: executable-poc
- Mode reason: `gf_media_split_svc` is exported from `libgpac`, but the provided sanitizer target includes `MP4Box`, and the suspected function is reached by the real MP4Box import path for `:svcmode=split` at `applications/mp4box/fileimport.c:2142`.
- Confirming target: sanitizer-built `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/MP4Box`
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: not applicable; confirmation came from the real sanitizer-built executable.
- Related library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Related library API/entrypoint: `gf_media_split_svc`, reached through MP4Box import handling.
- Harness design rationale: not applicable
- Harness evidence role: no harness evidence was used

## Workspace

- Output directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024`
- Workspace directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024/workspace`
- Build directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024/build`
- PoC directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024/pocs`
- Input directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024/inputs`
- Run directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024/runs`
- Artifact directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024/artifacts`
- Shared read-only artifacts: repository checkout and sanitizer build under `/home/kery-qi/yf/gpac`

## Case

- ID: case-024
- File: `src/media_tools/isom_tools.c`
- Function: `gf_media_split_svc`
- Type: Null Pointer Dereference
- Notes: CSV row 24 supplied no extra notes.

## PoC

- Generator: `/home/kery-qi/yf/gpac/row-validation-output/case-024/pocs/make_case024_mp4.py`
- Generator SHA-256: `added405155e36c37bcc0baa5e96620d68236e5cd2a495efa8c0d85aa40ce0b7`
- Input: `/home/kery-qi/yf/gpac/row-validation-output/case-024/inputs/case024_svc_bad_pps.mp4`
- Input SHA-256: `414101696a4fe93462e3eecacd6bf850a8644136b97b121924b6f4c2bed1c98f`
- Command:

```bash
/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/MP4Box \
  -add /home/kery-qi/yf/gpac/row-validation-output/case-024/inputs/case024_svc_bad_pps.mp4:svcmode=split \
  -new /home/kery-qi/yf/gpac/row-validation-output/case-024/tmp/case024_out.mp4
```

- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-024`
- Environment: captured by `validate_case.py`; notable options include `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1` and `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`
- Timeout: 10 seconds
- Confirming run logs:
  - `/home/kery-qi/yf/gpac/row-validation-output/case-024/runs/20260603T093416Z.stderr.txt`
  - `/home/kery-qi/yf/gpac/row-validation-output/case-024/runs/20260603T093442Z.stderr.txt`

## Evidence

- Run count: 2 confirming executable runs, both reproduced the same UBSan diagnostic. Two earlier exploratory runs did not confirm because the first input shape either exited the SVC split path early or failed setup parsing.
- Exit code: `-6` for both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt:

```text
/home/kery-qi/yf/gpac/src/media_tools/isom_tools.c:1881:32: runtime error: member access within null pointer of type 'AVC_PPS'
    #0 ... in gf_media_split_svc /home/kery-qi/yf/gpac/src/media_tools/isom_tools.c:1881:32
    #1 ... in import_file /home/kery-qi/yf/gpac/applications/mp4box/fileimport.c:2142:8
SUMMARY: UndefinedBehaviorSanitizer: undefined-behavior /home/kery-qi/yf/gpac/src/media_tools/isom_tools.c:1881:32
```

- Relevant stack/source frames:
  - `src/media_tools/isom_tools.c:1881`: `if (avc_state->s_info.pps->id == pps[i])`
  - `applications/mp4box/fileimport.c:2142`: `e = gf_media_split_svc(dest, check_track_for_svc, (svc_mode==2) ? 1 : 0);`

## Reasoning

The input is a minimal MP4 containing a video `svc1` sample entry with an explicit `svcC` configuration. The sample payload is a length-prefixed SVC slice whose Exp-Golomb-coded PPS id is invalid. During SVC splitting, `gf_media_split_svc` calls `gf_avc_parse_nalu` while scanning the first sample to determine SVC track ordering. For the malformed SVC slice, the parser does not leave a valid `avc_state->s_info.pps`, but the caller immediately dereferences `avc_state->s_info.pps->id` at line 1881. UBSan reports this as null pointer member access, and the stack ties the failure to the suspected function and the executable MP4Box import path.

This satisfies the executable validation constraint because the confirming evidence comes from running the provided sanitizer-built `MP4Box` executable, not from a custom harness.

## Limitations

The PoC is a minimized synthetic MP4, not a naturally occurring media sample. The provided binary path was a sanitizer build directory rather than a single file, so the confirming executable was selected from that directory. The sanitizer evidence is UBSan null-member access; no ASan-only crash was needed for confirmation.

## Remediation Hint

Check the return value and parser state after `gf_avc_parse_nalu` before using `avc_state->s_info.pps`. In the SVC-slice branches, reject the sample with `GF_NON_COMPLIANT_BITSTREAM` when the parser fails or when `avc_state->s_info.pps` is NULL, instead of dereferencing it.
