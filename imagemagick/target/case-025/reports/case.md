# case-025 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LSan reported reproducible memory leaks in two executable runs.
- Reason: `identify -ping` with a one-scene YUV input reaches `ReadYUVImage`; the function allocates `chroma_image` with `CloneImage()` at `coders/yuv.c:208` and can immediately break at `coders/yuv.c:220-222` before destroying that image.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Provided binary path: /home/kery-qi/yf/imagemagick/build/utilities
- Confirming executable: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Libtool executable: /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick
- Confirming executable SHA-256: 6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4
- Libtool executable SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- MagickCore shared library SHA-256: 5298ad45a7870b7cc90863faaa8752d3745d859c0cd24138180b08cd2cb45d31
- MagickWand shared library SHA-256: f896a5cef840ee356cb931f6fc1274dbb2134cc1123f9768434bf048ca06e3d3
- Sanitizer family: ASan/LSan build with UBSan diagnostics also enabled

## Validation Mode

- Mode: executable-poc
- Mode reason: `ReadYUVImage` is the registered decoder for the YUV format and is reached through the sanitized ImageMagick command-line executable. The provided target was the built utilities directory, and confirmation was obtained by running the `magick` executable from that directory.
- Confirming target: `/home/kery-qi/yf/imagemagick/build/utilities/magick identify -ping -size 2x2 yuv:/home/kery-qi/yf/imagemagick/row-validation-output/case-025/inputs/tiny_2x2.yuv[0]`
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: No harness was needed because the normal ImageMagick CLI can drive the YUV decoder.
- Related library: Not used
- Related library API/entrypoint: Not used
- Harness design rationale: Not used
- Harness evidence role: Not used

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-025
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-025/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-025/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-025/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-025/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-025/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-025/artifacts
- Shared read-only artifacts: source checkout and sanitizer build under /home/kery-qi/yf/imagemagick

## Case

- ID: case-025
- File: coders/yuv.c
- Function: ReadYUVImage
- Type: Memory Leak
- Notes: CSV row 25 only; no other rows were processed.

## PoC

- Files:
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-025/pocs/generate_yuv.py
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-025/pocs/run_ping_yuv.sh
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-025/inputs/tiny_2x2.yuv
- PoC script SHA-256: c1a3719ca643dbba1307c68c963c5a1860060aeed62553a4d762886fdce054f8
- Run script SHA-256: 43e9f24b3c7a3bf9294b8fd5762a223f7de51540a43b360194e3f40edb14374b
- Input SHA-256: 63cb42b349865879f29348b8052985b0e15cc1a35376a6d25e3252a67a6c959d
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/imagemagick/row-validation-output/case-025 --cwd /home/kery-qi/yf/imagemagick --timeout 20 --enable-leaks -- env UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 /home/kery-qi/yf/imagemagick/row-validation-output/case-025/pocs/run_ping_yuv.sh`
- Working directory: /home/kery-qi/yf/imagemagick
- Environment: helper-captured ASAN_OPTIONS enabled leak detection; command-level `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1` allowed leak checking despite unrelated UBSan function-pointer diagnostics.
- Timeout: 20 seconds

## Evidence

- Confirming run logs:
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-025/runs/20260603T123259Z.run.json
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-025/runs/20260603T123259Z.stderr.txt
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-025/runs/20260603T123329Z.run.json
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-025/runs/20260603T123329Z.stderr.txt
- Exit code: -6 for both confirming runs due sanitizer abort after LSan report.
- Sanitizer kind: LSan via AddressSanitizer leak detector.
- Relevant excerpt: `ERROR: LeakSanitizer: detected memory leaks`; `Direct leak of 13512 byte(s) in 1 object(s)`; final summary `AddressSanitizer: 56396 byte(s) leaked in 23 allocation(s).`
- Top relevant stack frames:
  - `CloneImage` at `/home/kery-qi/yf/imagemagick/build/../MagickCore/image.c:817`
  - `ReadYUVImage` at `/home/kery-qi/yf/imagemagick/build/../coders/yuv.c:208`
  - `ReadImage` at `/home/kery-qi/yf/imagemagick/build/../MagickCore/constitute.c:736`
  - `PingImage` at `/home/kery-qi/yf/imagemagick/build/../MagickCore/constitute.c:315`
  - `IdentifyImageCommand` at `/home/kery-qi/yf/imagemagick/build/../MagickWand/identify.c:309`
- Source link: `coders/yuv.c:208` allocates `chroma_image`; `coders/yuv.c:220-222` breaks in ping/scene-limited mode before `DestroyImage(chroma_image)` is reached.
- Run count: 2 confirming LSan runs, plus one initial UBSan-aborted exploratory run with leak detection disabled.

## Reasoning

The input is a minimal 2x2 raw YUV file with a `[0]` scene selector. The selector causes `image_info->number_scenes` to be nonzero, and `identify -ping` sets `image_info->ping`. In `ReadYUVImage`, `chroma_image` is cloned before the ping/scene-limited exit check. For scene 0 with one requested scene, the condition at `coders/yuv.c:220-222` is true and exits the decoding loop before any cleanup of `chroma_image`. LSan attributes the direct leak and many indirect child allocations to that `CloneImage` call in `ReadYUVImage`, so the reported memory leak is tied to the suspected function and file.

## Limitations

The sanitizer build also emits unrelated UBSan function-pointer diagnostics in `MagickCore/splay-tree.c` during image-info cloning. Those diagnostics were made non-fatal for the confirming leak runs so LSan could execute at process exit. The leak validation is specific to ping mode with a scene-limited YUV read; non-ping full decoding was not needed to validate this row.

## Remediation Hint

Destroy `chroma_image` before the ping/scene early exit, or move the ping/scene-limited break before cloning `chroma_image` when no chroma processing will be performed.
