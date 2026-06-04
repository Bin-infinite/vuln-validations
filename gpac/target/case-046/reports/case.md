# case-046 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reports a store to a null pointer of type `u32` in `gf_isom_clone_track`.
- Reason: the exported API accepts a `u32 *dest_track` output parameter but writes through it at `src/isomedia/isom_write.c:4658` without validating that the caller supplied a non-null pointer. A valid source MP4 and writable destination drive the clone to completion, then `dest_track == NULL` triggers the sanitizer diagnostic in the suspected function.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Binary SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Sanitizer family: ASan/UBSan build; this case is detected by UBSan null-pointer checking.

## Validation Mode

- Mode: library-harness
- Mode reason: `gf_isom_clone_track` is declared in `include/gpac/isomedia.h` and exported from sanitizer-built `libgpac.so`, so the vulnerable surface is a library API. The provided sanitizer path is an install-style binary directory containing `libgpac.so`, `MP4Box`, and `gpac`; the confirming run links to and executes the sanitizer-built library function directly.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Auxiliary harness used: no; the harness is the confirming library validation artifact.

## Harness Details

- Harness used: yes, /home/kery-qi/yf/gpac/row-validation-output/case-046/pocs/clone_track_null_dest_track.c
- Harness necessity: the suspected defect is an exported library API contract issue in an output pointer, and the command-line tools do not expose a natural option to pass a null `dest_track` pointer. A harness is required to exercise that caller-controlled API argument.
- Related library: sanitizer-built libgpac at /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library API/entrypoint: `gf_isom_clone_track(GF_ISOFile *orig_file, u32 orig_track, GF_ISOFile *dest_file, GF_ISOTrackCloneFlags flags, u32 *dest_track)`
- Harness design rationale: the harness initializes GPAC, opens a valid MP4 from this case's `inputs/`, opens a writable destination MP4, and calls `gf_isom_clone_track(src, 1, dst, 0, NULL)`. This avoids malformed-file setup crashes and reaches the end of the real clone path before testing the null output parameter.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-046
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-046/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-046/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-046/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-046/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-046/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-046/artifacts
- Shared read-only artifacts: source repository at /home/kery-qi/yf/gpac and sanitizer build directory at /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc. The source MP4 was copied from /home/kery-qi/yf/gpac/share/res/gpac.mp4 into the case input directory.

## Case

- ID: case-046
- File: src/isomedia/isom_write.c
- Function: gf_isom_clone_track
- Type: Null Pointer Dereference
- Notes: CSV row contained no additional notes.

## PoC

- Files:
  - Harness source: /home/kery-qi/yf/gpac/row-validation-output/case-046/pocs/clone_track_null_dest_track.c
  - Harness binary: /home/kery-qi/yf/gpac/row-validation-output/case-046/build/clone_track_null_dest_track
  - Input MP4: /home/kery-qi/yf/gpac/row-validation-output/case-046/inputs/gpac.mp4
  - Case-local generated configuration header: /home/kery-qi/yf/gpac/row-validation-output/case-046/build/include/gpac/configuration.h
- File hashes:
  - Harness source SHA-256: d2983c6f81de1ac9b61f234be7e79279e79d9921a677cf0ca64d07baad4fa1b5
  - Harness binary SHA-256: c248801279841d47525e065a9d30e88ca51ec4e611d1019436e4dbb72ee74f4a
  - Input MP4 SHA-256: f7f909fb41fbf344240457caae906807375e33f0bdbc26a335884799c9f39553
- Build command: `gcc -g -O0 -fsanitize=address,undefined -I/home/kery-qi/yf/gpac/row-validation-output/case-046/build/include -I/home/kery-qi/yf/gpac/include /home/kery-qi/yf/gpac/row-validation-output/case-046/pocs/clone_track_null_dest_track.c -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -lgpac -o /home/kery-qi/yf/gpac/row-validation-output/case-046/build/clone_track_null_dest_track`
- Run command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-046 --cwd /home/kery-qi/yf/gpac/row-validation-output/case-046 --timeout 10 -- /home/kery-qi/yf/gpac/row-validation-output/case-046/build/clone_track_null_dest_track /home/kery-qi/yf/gpac/row-validation-output/case-046/inputs/gpac.mp4 /home/kery-qi/yf/gpac/row-validation-output/case-046/tmp/clone-null-3.mp4`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-046
- Environment: captured by run JSON; key options include `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1` and `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`.
- Timeout: 10 seconds

## Evidence

- Run logs:
  - /home/kery-qi/yf/gpac/row-validation-output/case-046/runs/20260603T100457Z.run.json
  - /home/kery-qi/yf/gpac/row-validation-output/case-046/runs/20260603T100516Z.run.json
- Exit code: 1 in both preserved runs
- Run count: 2 preserved sanitizer runs with the same UBSan finding
- Sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/gpac/src/isomedia/isom_write.c:4658:2: runtime error: store to null pointer of type 'u32' (aka 'unsigned int')`
- Relevant stack/source frames:
  - `#0 gf_isom_clone_track /home/kery-qi/yf/gpac/src/isomedia/isom_write.c:4658`
  - `#1 main /home/kery-qi/yf/gpac/row-validation-output/case-046/pocs/clone_track_null_dest_track.c:34`
- Source link: /home/kery-qi/yf/gpac/src/isomedia/isom_write.c:4658 contains `*dest_track = gf_list_count(dest_file->moov->trackList);`

## Reasoning

The null pointer dereference is confirmed. The PoC uses a valid source MP4 and writable destination so `gf_isom_clone_track` proceeds through normal track cloning. The only intentionally invalid value is the public output pointer `dest_track`, passed as `NULL`. UBSan reports the null store at the suspected source line inside `gf_isom_clone_track`, and the stack shows the harness call as the immediate caller. This satisfies the validation requirement for a sanitizer diagnostic tied directly to the suspected file and function.

## Limitations

The validation demonstrates the library API behavior for callers that can pass a null output pointer. It does not show a command-line `MP4Box` or `gpac` invocation that supplies a null pointer, because that pointer is an in-process C API argument. The supplied sanitizer binary path was a directory, so `libgpac.so.16.16.0` inside that directory was used as the confirming sanitizer target.

## Remediation Hint

Validate `dest_track` before writing through it. Either return `GF_BAD_PARAM` when `dest_track == NULL`, or allow optional output semantics by guarding the assignment with `if (dest_track)`.
