# case-057 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan float-cast-overflow diagnostics in `ReadPSImage`
- Reason: A minimal PostScript file with an extreme `%%BoundingBox` drives the sanitizer-built `magick identify` executable into `coders/ps.c:693` and `coders/ps.c:695`, where `ceil(...)` of an infinite/out-of-range page dimension is cast to `ssize_t`/`long`.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Binary SHA-256: 6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4
- Real executable: /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick
- Real executable SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- Related sanitized library: /home/kery-qi/yf/imagemagick/build/MagickCore/.libs/libMagickCore-7.Q16HDRI.so
- Related library SHA-256: 5298ad45a7870b7cc90863faaa8752d3745d859c0cd24138180b08cd2cb45d31
- Sanitizer family: ASan and UBSan build; confirming evidence is UBSan

## Validation Mode

- Mode: executable-poc
- Mode reason: `ReadPSImage` is a decoder reached from the provided sanitizer-built `magick` executable through normal image reading, so confirmation must come from running that executable on a crafted input.
- Confirming target: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: no harness was needed because `magick identify` reaches `ReadPSImage` through the normal PostScript input surface.
- Related library: not used
- Related library API/entrypoint: not used
- Harness design rationale: not used
- Harness evidence role: not used

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-057
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/artifacts
- Shared read-only artifacts: source checkout and sanitizer build under /home/kery-qi/yf/imagemagick

## Case

- ID: case-057
- File: coders/ps.c
- Function: ReadPSImage
- Type: Integer Overflow
- Notes: CSV row number 57 supplied only file/function/type metadata.

## PoC

- Files: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/inputs/huge-bbox.ps
- Input SHA-256: 5a4d737ebe77298dcd21d7f09634a485c8c007d9e2cc694ecd2f92afd85baeaa
- Run script: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/pocs/run_huge_bbox.sh
- Run script SHA-256: 75ef43c11a021e56203583985319ee05868f9cf1e016925932386ee5dfec5d8b
- Command: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/pocs/run_huge_bbox.sh
- Working directory: /home/kery-qi/yf/imagemagick
- Environment: `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`, `ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1`; validator also captured its sanitizer defaults in run JSON.
- Timeout: 10 seconds

## Evidence

- Run log: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/runs/20260603T164500Z.stderr.txt
- Repeat run log: /home/kery-qi/yf/imagemagick/row-validation-output/case-057/runs/20260603T164419Z.stderr.txt
- Exit code: 0 for both non-halting UBSan runs
- Sanitizer kind: UBSan
- Relevant excerpt: `../coders/ps.c:693:28: runtime error: inf is outside the range of representable values of type 'long'`
- Additional excerpt: `../coders/ps.c:695:29: runtime error: inf is outside the range of representable values of type 'long'`
- Relevant stack/source frames: `ReadPSImage` at `/home/kery-qi/yf/imagemagick/build/../coders/ps.c:693:28` and `:695:29`; caller chain includes `ReadImage`, `ReadStream`, `PingImage`, `PingImages`, and `IdentifyImageCommand`.
- Source link: /home/kery-qi/yf/imagemagick/coders/ps.c lines 682-696 parse PostScript bounds and cast derived page width/height through `ssize_t`.
- Run count: two reproducible case-relevant executable runs, plus one initial halting run that stopped on an unrelated startup UBSan diagnostic.

## Reasoning

`ReadPSInfo` accepts the PoC's `%%BoundingBox: 0 0 1e308 1e308` values and stores them in `info.bounds`. In `ReadPSImage`, the width and height differences are multiplied by the default resolution ratio and passed through `ceil`; the result overflows to infinity/out-of-range for `long` when cast to `ssize_t`. UBSan reports both casts at the suspected function and file while the stack shows the normal `magick identify` executable path. This directly validates the CSV hypothesis as a sanitizer-detectable integer conversion overflow in `ReadPSImage`.

## Limitations

The executable also emits unrelated UBSan function-pointer mismatch diagnostics in `MagickCore/splay-tree.c` during startup/option cloning. The confirming runs intentionally used non-halting UBSan so execution continued to the PostScript decoder; the verdict relies only on the later `coders/ps.c` diagnostics. Ghostscript delegate configuration is unavailable in this environment, but the validated overflow occurs before successful delegate rendering is required.

## Remediation Hint

Before casting derived PostScript page dimensions to `ssize_t` or assigning to `size_t`, reject non-finite values and values outside the target integer range, and fail the read with an image exception instead of continuing with wrapped or undefined geometry.
