# case-024 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LSan reported a direct leak from `url_open_dyn_buf_internal()` reached by `iamf_write_mixing_presentation()`.
- Reason: The sanitizer-built `build/ffmpeg` executable reproducibly leaks the dynamic AVIO buffer allocated at `libavformat/iamf_writer.c:758` when the IAMF mix presentation writer returns early on mismatched annotation counts.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build
- Confirming executable: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Binary SHA-256: ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6
- Sanitizer family: ASan build with LeakSanitizer enabled for the confirming runs; FFmpeg was built with `-fsanitize=address,undefined`.

## Validation Mode

- Mode: executable-poc
- Mode reason: `iamf_write_mixing_presentation()` is static libavformat muxer code linked into the provided sanitizer-built `ffmpeg` executable, and the IAMF muxer exposes this path through normal output stream-group options.
- Confirming target: `/home/kery-qi/yf/ffmpeg/build/ffmpeg` with a lavfi-generated stereo input and IAMF stream-group options.
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not applicable; the sanitizer-built executable reaches the vulnerable muxer path directly.
- Related library: libavformat IAMF muxer, but validation was performed through the executable target.
- Related library API/entrypoint: `iamf_write_header()` -> `ff_iamf_write_descriptors()` -> `iamf_write_mixing_presentation()`.
- Harness design rationale: Not applicable; no self-written harness was used.
- Harness evidence role: Not applicable; all confirming evidence comes from running `build/ffmpeg`.

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024/artifacts
- Shared read-only artifacts: `/home/kery-qi/yf/ffmpeg/build/ffmpeg` and the repository checkout under `/home/kery-qi/yf/ffmpeg`.

## Case

- ID: case-024
- File: libavformat/iamf_writer.c
- Function: iamf_write_mixing_presentation
- Type: Memory Leak
- Notes: CSV row 24 supplied no extra notes.

## PoC

- Files: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-024/pocs/run_case024.sh`; `/home/kery-qi/yf/ffmpeg/row-validation-output/case-024/inputs/audio_element_stereo.txt`; `/home/kery-qi/yf/ffmpeg/row-validation-output/case-024/inputs/mix_presentation_mismatched_annotations.txt`
- Input hashes: `audio_element_stereo.txt` SHA-256 `05156c7a6aee67989f250fb62698d7948157cde56e7bd7ce2d55657723fecd23`; `mix_presentation_mismatched_annotations.txt` SHA-256 `14c2093d09fec341ab24fd2bbbf90d237bc1bb55006e19f000b21fc35c67df88`; `run_case024.sh` SHA-256 `f8ebd6b0fe3c96f91f09d40ce47aab0721b2876d9e0c4bde732999d93816f4c5`
- Command: `bash -lc 'export ASAN_OPTIONS=detect_leaks=1:halt_on_error=0:abort_on_error=0:symbolize=1; export LSAN_OPTIONS=detect_leaks=1:symbolize=1; /home/kery-qi/yf/ffmpeg/row-validation-output/case-024/pocs/run_case024.sh'`
- Working directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-024
- Environment: Leak detection was enabled inside the executed shell with `ASAN_OPTIONS=detect_leaks=1:halt_on_error=0:abort_on_error=0:symbolize=1` and `LSAN_OPTIONS=detect_leaks=1:symbolize=1`; the validator-captured default sanitizer environment is recorded in each run JSON.
- Timeout: 20 seconds

## Evidence

- Run log: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-024/runs/20260603T114116Z.stderr.txt` and `/home/kery-qi/yf/ffmpeg/row-validation-output/case-024/runs/20260603T114155Z.stderr.txt`
- Exit code: 234 in both leak-enabled confirming runs.
- Sanitizer kind: LeakSanitizer reported through AddressSanitizer.
- Relevant excerpt: `ERROR: LeakSanitizer: detected memory leaks`; `Direct leak of 1336 byte(s) in 1 object(s)`; `SUMMARY: AddressSanitizer: 1336 byte(s) leaked in 1 allocation(s).`
- Relevant stack/source frames: `url_open_dyn_buf_internal /home/kery-qi/yf/ffmpeg/build/src/libavformat/aviobuf.c:1348:11`; `iamf_write_mixing_presentation /home/kery-qi/yf/ffmpeg/build/src/libavformat/iamf_writer.c:758:15`; `ff_iamf_write_descriptors /home/kery-qi/yf/ffmpeg/build/src/libavformat/iamf_writer.c:907:15`; `iamf_write_header /home/kery-qi/yf/ffmpeg/build/src/libavformat/iamfenc.c:121:11`.
- Triggering error path: stderr includes `Inconsistent amount of labels in submix 0 from Mix Presentation id #1`, matching the early return at `libavformat/iamf_writer.c:789-792`.
- Run count: 3 captured validator runs total; 2 leak-enabled confirming runs with sanitizer detection, plus 1 initial run with the validator default `detect_leaks=0`.

## Reasoning

The writer allocates `dyn_bc` with `avio_open_dyn_buf(&dyn_bc)` near the start of `iamf_write_mixing_presentation()`. The PoC supplies one mix-level annotation and no corresponding submix-element annotation. That reaches the label-count check after the dynamic buffer has been opened; the function logs the inconsistent-label error and returns `AVERROR(EINVAL)` before the normal `ffio_free_dyn_buf(&dyn_bc)` cleanup at the end of the function. LeakSanitizer reports the leaked allocation from `url_open_dyn_buf_internal()` with the suspected function as the allocation caller, so the evidence validates the reported memory leak.

## Limitations

The report validates the mismatched-annotation early-return path only. The same function contains other early returns after `avio_open_dyn_buf()`, such as failed parameter-definition serialization or invalid sound-system handling, but those variants were not separately exercised.

## Remediation Hint

Route all returns after `avio_open_dyn_buf(&dyn_bc)` through a cleanup block that calls `ffio_free_dyn_buf(&dyn_bc)` before returning the error, or free the dynamic buffer immediately before each early return.
