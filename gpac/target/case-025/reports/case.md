# case-025 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reported a direct leak from `gf_bs_new` called by `MergeTrack` at `src/isomedia/track.c:644`.
- Reason: A fragmented MP4 with an empty `trun` reaches `MergeTrack` with fragment-boundary signaling enabled. `MergeTrack` allocates a cloned fragment-template bitstream, but because there are no samples, execution never reaches `stbl_AppendTrafMap`, the only path that transfers ownership of `moof_template`.

## Target

- Repository: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Worktree dirty at init: `true`
- Sanitizer binary argument: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- Confirming executable: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac`
- Confirming executable SHA-256: `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- Supporting seed generator executable: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/MP4Box`
- Supporting seed generator SHA-256: `c6a3a2f18c4fffb88753101cb0bf364a2596f7617a0ca8dc4eb23e0856de5a9f`
- Sanitizer family: `ASan` build with `LSan` leak detection enabled by the helper script.

## Validation Mode

- Mode: executable-poc
- Mode reason: `MergeTrack` is libgpac library code, but the provided sanitizer target is a GPAC executable bundle. The confirmation uses the sanitizer-built `gpac` executable and the real ISOBMFF demuxer/filter input surface.
- Confirming target: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac -i INPUT:gfreg=mp4dmx:sigfrag inspect:log=null`
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not applicable; the case is confirmed by running the sanitizer-built executable.
- Related library: `libgpac.so.16.16.0`, ISOBMFF reader code.
- Related library API/entrypoint: `gf_isom_open_progressive` through the `mp4dmx` filter, then `MergeFragment` to `MergeTrack`.
- Harness design rationale: Not applicable; no custom harness was used.
- Harness evidence role: Not applicable.

## Workspace

- Output directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025`
- Workspace directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025/workspace`
- Build directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025/build`
- PoC directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025/pocs`
- Input directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025/inputs`
- Run directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025/runs`
- Artifact directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025/artifacts`
- Shared read-only artifacts: `/home/kery-qi/yf/gpac/share/res/gpac.mp4` was used only to generate a tiny fragmented seed in this case workspace.

## Case

- ID: `case-025`
- File: `src/isomedia/track.c`
- Function: `MergeTrack`
- Type: `Memory Leak`
- Notes: The CSV row supplied only file, function, id, and type.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-025/inputs/seed-fragmented.mp4`, `/home/kery-qi/yf/gpac/row-validation-output/case-025/inputs/empty-trun.mp4`, `/home/kery-qi/yf/gpac/row-validation-output/case-025/pocs/generate_empty_trun.py`, `/home/kery-qi/yf/gpac/row-validation-output/case-025/pocs/run_empty_trun_sigfrag.sh`
- Seed SHA-256: `937e5afa140d343aa05a37f45e7ddc857077da49ac52c4837f2caf758629cbf8`
- PoC input SHA-256: `297586491466fdaba4dc15e98a2efbc52e1fa418d6f21bab7139de56af4b7b0f`
- Input construction: `MP4Box -frag 100` created a 1898-byte fragmented MP4 seed. The PoC changes only the `trun.sample_count` field at byte offset 916 from `1` to `0`.
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-025 --cwd /home/kery-qi/yf/gpac/row-validation-output/case-025 --timeout 20 --enable-leaks -- /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac -i /home/kery-qi/yf/gpac/row-validation-output/case-025/inputs/empty-trun.mp4:gfreg=mp4dmx:sigfrag inspect:log=null`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-025`
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1`, `LSAN_OPTIONS=detect_leaks=1`, plus the helper's UBSan/MSan/TSan defaults.
- Timeout: 20 seconds.

## Evidence

- Run logs: `/home/kery-qi/yf/gpac/row-validation-output/case-025/runs/20260603T093547Z.stderr.txt` and `/home/kery-qi/yf/gpac/row-validation-output/case-025/runs/20260603T093653Z.stderr.txt`
- Run JSONs: `/home/kery-qi/yf/gpac/row-validation-output/case-025/runs/20260603T093547Z.run.json` and `/home/kery-qi/yf/gpac/row-validation-output/case-025/runs/20260603T093653Z.run.json`
- Exit code: `-6` for both confirming runs, caused by `abort_on_error=1` after the LSan report.
- Sanitizer kind: `LSan` reported by an `ASan` instrumented executable.
- Relevant excerpt: `ERROR: LeakSanitizer: detected memory leaks`; `Direct leak of 512 byte(s) in 1 object(s) allocated from`; `gf_bs_new /home/kery-qi/yf/gpac/src/utils/bitstream.c:164:29`; `MergeTrack /home/kery-qi/yf/gpac/src/isomedia/track.c:644:10`.
- Relevant stack/source frames: `MergeTrack` at `src/isomedia/track.c:644`, direct caller `MergeFragment` at `src/isomedia/isom_intern.c:91`, parser caller `gf_isom_parse_movie_boxes_internal` at `src/isomedia/isom_intern.c:788`, and filter entrypoint `isoffin_setup` at `src/filters/isoffin_read.c:138`.
- Source link: `src/isomedia/track.c:612-662` allocates the cloned `moof_template` bitstream when `signal_frag_bounds` is set. `src/isomedia/track.c:850-856` transfers ownership only on the first sample in the fragment.

## Reasoning

The confirming command uses the real `gpac` filter pipeline with `mp4dmx:sigfrag`, which enables fragment-boundary signaling and calls `gf_isom_open_progressive`. The input is a structurally valid fragmented MP4 seed except for a zero-sample `trun`. In `MergeTrack`, `signal_frag_bounds` is true and `is_first_merge` is true, so the code clones the `moof` and allocates a `GF_BitStream` for a fragment template. The sample loop is controlled by `trun->sample_count`; because it is zero, the loop body never reaches `stbl_AppendTrafMap`, where ownership of `moof_template` would be transferred to the sample table. LeakSanitizer then reports a leak allocated at `MergeTrack` line 644. The stack includes the suspected function and the direct fragment parsing caller, so this validates the CSV hypothesis.

## Limitations

The helper's initial `--binary` value is a directory supplied by the orchestrator, so the report records both that path and the concrete confirming executable inside it. The reproducer specifically covers the `signal_frag_bounds` path; the ordinary `MP4Box -fuzz-chk` and `gpac` runs on the unmodified seed did not leak.

## Remediation Hint

Ensure `moof_template` is released on every `MergeTrack` path that does not transfer it to `stbl_AppendTrafMap`. A narrow fix is to free `moof_template` before returning when no first sample is processed, and to add cleanup before early returns after the template allocation.
