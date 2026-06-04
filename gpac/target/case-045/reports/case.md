# case-045 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reports null member access in `gf_isom_release_segment` at `src/isomedia/isom_read.c:3473:20`.
- Reason: a crafted local MP4 with an external track (`extk`/`extl`) is opened through public libgpac parsing, then the public `gf_isom_release_segment` API dereferences `trak->Media` without checking that the external track has no media box.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: None, because the provided binary path is a directory.
- Sanitized library used: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Sanitized library SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Sanitizer family: UBSan with ASan runtime options also present in the sanitized build.

## Validation Mode

- Mode: library-harness
- Mode reason: `gf_isom_release_segment` is exported by libgpac and declared in `include/gpac/isomedia.h`; the validating action is a library API call after parsing a local MP4 through `gf_isom_open`.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Auxiliary harness used: no; the harness is the confirming driver for the libgpac API.

## Harness Details

- Harness used: /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/release_segment_null.c
- Harness necessity: the requested target is library code. The harness provides the smallest stable public-API sequence that opens a crafted local MP4 and calls the exported release API.
- Related library: libgpac, /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library API/entrypoint: `gf_isom_open(argv[1], GF_ISOM_OPEN_READ, NULL)` followed by `gf_isom_release_segment(movie, GF_TRUE)`.
- Harness design rationale: the generated MP4 contains `moov/mvex` and an external track (`extk` with `tkhd` and `extl`). GPAC parses this as a fragmented movie with a track that has `Media == NULL`; `gf_isom_release_segment` then iterates the track list and dereferences `trak->Media->information`.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-045
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-045/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-045/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-045/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-045/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-045/artifacts
- Shared read-only artifacts: repository checkout and sanitizer build directory under /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc

## Case

- ID: case-045
- File: src/isomedia/isom_read.c
- Function: gf_isom_release_segment
- Type: Null Pointer Dereference
- Notes: CSV row 45 from /home/kery-qi/yf/gpac/gpac.csv

## PoC

- Files:
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/gen_extk_no_mdia.py, SHA-256 a67501857aca62bae71606b0c005ef6025940bcc917d0aa31fd5179300cf3763
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/inputs/extk_no_mdia.mp4, SHA-256 eff197ccc835f3473a1d0ace6853d9830a0746bb6d84946ccae53dd914094d81, 304 bytes
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/release_segment_null.c, SHA-256 f323d33ad651fb5eb1d9eec0252469bcf0243e10d719eac020f12f227d5f5c55
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/build_harness.sh, SHA-256 f0b1a0407fe48383ddcd29ed4f6adf542cf5d41e27523da43b0af94604369855
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/run_harness.sh, SHA-256 d6719f899a58a7d9f3f230fc8ff73b9581ce00b198929a9cc033d46780471657
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/build/release_segment_null, SHA-256 5bc131713d580fda6314c3c603e74f20d58e7497f37285b5690eacd6fca76ffb
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-045 --cwd /home/kery-qi/yf/gpac/row-validation-output/case-045 --timeout 10 -- /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/run_harness.sh`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-045
- Environment: ASAN_OPTIONS/UBSAN_OPTIONS/MSAN_OPTIONS/TSAN_OPTIONS/LSAN_OPTIONS captured in run JSON
- Timeout: 10 seconds

## Evidence

- Run log:
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/runs/20260603T101207Z.stderr.txt
  - /home/kery-qi/yf/gpac/row-validation-output/case-045/runs/20260603T101228Z.stderr.txt
- Exit code: -6 in both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `runtime error: member access within null pointer of type 'struct __tag_media_box'`
- Relevant stack/source frames:
  - `gf_isom_release_segment /home/kery-qi/yf/gpac/src/isomedia/isom_read.c:3473:20`
  - `main /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/release_segment_null.c:13:9`
- Run count: 2 confirming runs, both with the same UBSan finding.

## Reasoning

The source checks `movie`, `movie->moov`, and `movie->moov->mvex` before iterating `movie->moov->trackList`, but it does not check the per-track `trak->Media` pointer before line 3473. The crafted MP4 is accepted as a fragmented file with one external track; `MP4Box -info` reports "External Track from (null) trackID 1", confirming the parser accepts the external-track shape. When the harness calls `gf_isom_release_segment(movie, GF_TRUE)`, UBSan reports null member access exactly at the suspected function and source line. This validates the CSV-row null pointer dereference.

## Limitations

The confirmation is through libgpac APIs rather than a GPAC command-line executable workflow. This is appropriate for this row because the suspected function is an exported library API. The provided sanitizer path is a directory, so the report records the actual sanitized libgpac shared object hash separately.

## Remediation Hint

Guard per-track fields in `gf_isom_release_segment` before dereferencing them. In particular, skip or reject tracks where `trak`, `trak->Media`, or `trak->Media->information` is NULL, and keep the reset-table path similarly guarded before using `sampleTable`.
