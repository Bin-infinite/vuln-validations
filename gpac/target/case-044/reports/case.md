# case-044 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan detected member access through a null `GF_HintMediaHeaderBox *`.
- Reason: The crafted local MP4 has a hint track whose `minf` lacks `hmhd`/`nmhd`; `IsHintTrack` accepts this state, then `gf_isom_setup_hint_track` dereferences the null `InfoHeader` at `src/isomedia/hint_track.c:120`.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: directory input; confirming library `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0` SHA-256 `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Sanitizer family: UBSan with ASan also linked in the sanitizer build

## Validation Mode

- Mode: library-harness
- Mode reason: `gf_isom_setup_hint_track` is an exported libgpac ISO media API declared in `include/gpac/isomedia.h`; the provided target path is a sanitizer build directory containing `libgpac.so`, `MP4Box`, and `gpac`, not a single executable-only validation target.
- Confirming target: `/home/kery-qi/yf/gpac/row-validation-output/case-044/build/setup_hint_harness` linked to sanitizer-built `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16`
- Auxiliary harness used: no; the harness is the confirming evidence for this library API case.

## Harness Details

- Harness used: yes
- Harness necessity: The normal `MP4Box -hint` path creates a new hint track with an `hmhd` box through `gf_isom_new_track`, so it does not expose the malformed parsed-library state needed to test the exported setup API with a missing `InfoHeader`.
- Related library: sanitizer-built libgpac shared library at `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Related library API/entrypoint: `gf_isom_open(..., GF_ISOM_OPEN_EDIT, ...)`, `gf_isom_get_track_count`, `gf_isom_get_media_type`, and confirming call `gf_isom_setup_hint_track(file, hint_track, GF_ISOM_HINT_RTP)`
- Harness design rationale: The harness opens a local malformed MP4 in edit mode, finds the parsed hint track by media type, then calls the public setup API exactly once. The input generator creates valid top-level ISO boxes with one hint track whose `minf` contains `dinf` and `stbl` but intentionally omits the media header box.
- Harness evidence role: confirming evidence; both captured PoC runs are from this harness linked against the sanitizer-built target library.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-044
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-044/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-044/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-044/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-044/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-044/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-044/artifacts
- Shared read-only artifacts: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`; source checkout `/home/kery-qi/yf/gpac`

## Case

- ID: case-044
- File: src/isomedia/hint_track.c
- Function: gf_isom_setup_hint_track
- Type: Null Pointer Dereference
- Notes: CSV row 44 supplied no additional notes.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-044/pocs/make_missing_hmhd_mp4.py`, `/home/kery-qi/yf/gpac/row-validation-output/case-044/pocs/setup_hint_harness.c`, `/home/kery-qi/yf/gpac/row-validation-output/case-044/inputs/missing_hmhd_hint.mp4`
- Input SHA-256: `961dc4f0a21fb0027911f830dc73e5e55121c59e8bb8aae5b7135f8c24b6a55d`
- Harness SHA-256: `972a634f8851bdb8507129488470c144fbde88b676c671f80b41fa343ffbce49`
- Build command: `clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -DGPAC_HAVE_CONFIG_H -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include /home/kery-qi/yf/gpac/row-validation-output/case-044/pocs/setup_hint_harness.c -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -lgpac -lm -ldl -lpthread -lz -llzma -o /home/kery-qi/yf/gpac/row-validation-output/case-044/build/setup_hint_harness`
- Command: `/home/kery-qi/yf/gpac/row-validation-output/case-044/build/setup_hint_harness /home/kery-qi/yf/gpac/row-validation-output/case-044/inputs/missing_hmhd_hint.mp4`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-044`
- Environment: validator defaults captured in run JSON, including `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`
- Timeout: 10 seconds

## Evidence

- Run logs: `/home/kery-qi/yf/gpac/row-validation-output/case-044/runs/20260603T095819Z.stderr.txt` and `/home/kery-qi/yf/gpac/row-validation-output/case-044/runs/20260603T095841Z.stderr.txt`
- Exit code: `-6` for both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `runtime error: member access within null pointer of type 'GF_HintMediaHeaderBox'`
- Relevant stack/source frames: `gf_isom_setup_hint_track /home/kery-qi/yf/gpac/src/isomedia/hint_track.c:120:12`; caller `main /home/kery-qi/yf/gpac/row-validation-output/case-044/pocs/setup_hint_harness.c:24:24`
- Source link: `src/isomedia/hint_track.c:118-122` assigns `hmhd` from `trak->Media->information->InfoHeader`, dereferences `hmhd->subType`, then writes `hmhd->subType = HintType`.
- Run count: 2 confirming harness runs, both sanitizer-detected.

## Reasoning

The vulnerable state is reachable through parsed library objects: `IsHintTrack` returns true for a hint media track when `InfoHeader` is null, as shown by the comment that QuickTime hint tracks may omit this box. `gf_isom_setup_hint_track` does not preserve that null-tolerant behavior; it casts the same field to `GF_HintMediaHeaderBox *` and immediately reads `hmhd->subType`. The UBSan diagnostic points exactly to that dereference in the suspected function, and the second run reproduced the same finding.

## Limitations

The confirmation is for the exported libgpac API path with a local malformed MP4 opened in edit mode. I did not confirm a separate `MP4Box` command-line workflow because the normal hinting command creates a well-formed new hint track with `hmhd`; executable-level testing would be a different reachability question from this library API case.

## Remediation Hint

Handle a null `trak->Media->information->InfoHeader` in `gf_isom_setup_hint_track` before dereferencing it. Either reject missing media headers with `GF_BAD_PARAM` or create/attach an `hmhd` box consistently with `gf_isom_new_track` before reading or writing `subType`.
