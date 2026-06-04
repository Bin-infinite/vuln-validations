# case-039 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reports out-of-range conversion to `long` in `ReadPSImage` at `coders/ps.c:693` and `coders/ps.c:695`.
- Reason: A crafted EPS file with a very large `%%BoundingBox` is parsed by the normal ImageMagick `magick identify` executable path and deterministically reaches the bounding-box-to-page-geometry casts in the suspected function.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: true
- Binary: /home/kery-qi/yf/imagemagick/build/utilities
- Binary SHA-256: not available because the provided sanitizer binary path is a directory; executed libtool target `/home/kery-qi/yf/imagemagick/build/utilities/.libs/magick` has SHA-256 `ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8`
- Sanitizer family: ASan and UBSan build flags are present; confirming evidence is UBSan.

## Validation Mode

- Mode: executable-poc
- Mode reason: `ReadPSImage` is compiled into the ImageMagick coder module used by the provided `magick` utility. The case was validated by running the sanitizer-built executable wrapper on a crafted EPS input.
- Confirming target: `/home/kery-qi/yf/imagemagick/build/utilities/magick identify /home/kery-qi/yf/imagemagick/row-validation-output/case-039/inputs/huge-bbox.eps`
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: N/A; the executable directly exposes the PS/EPS decoder through `magick identify`.
- Related library: N/A
- Related library API/entrypoint: N/A
- Harness design rationale: N/A
- Harness evidence role: N/A

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039/artifacts
- Shared read-only artifacts: repository checkout `/home/kery-qi/yf/imagemagick` and build tree `/home/kery-qi/yf/imagemagick/build`

## Case

- ID: case-039
- File: coders/ps.c
- Function: ReadPSImage
- Type: Integer Overflow
- Notes: CSV row 39 supplied only the file, function, id, and type.

## PoC

- Files: `/home/kery-qi/yf/imagemagick/row-validation-output/case-039/inputs/huge-bbox.eps` (SHA-256 `44bf405e23286ba4eb5b8f05f2086ebf673c87223e3817b655cf2efbb781b2d0`), `/home/kery-qi/yf/imagemagick/row-validation-output/case-039/pocs/run_huge_bbox.sh`
- Additional trial input: `/home/kery-qi/yf/imagemagick/row-validation-output/case-039/inputs/max-bbox.eps` (SHA-256 `ef5c2097dfa33664ec44ce9346f25bda1435fbd5653c2fdcdb1d2b58ba45a633`)
- Command: `env UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 /home/kery-qi/yf/imagemagick/row-validation-output/case-039/pocs/run_huge_bbox.sh`
- Working directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-039
- Environment: helper ASan/UBSan defaults were used; the confirming command overrides `UBSAN_OPTIONS` to `halt_on_error=0:print_stacktrace=1` so an unrelated pre-existing function-type UBSan diagnostic does not abort before the PS decoder.
- Timeout: 30 seconds

## Evidence

- Run log: `/home/kery-qi/yf/imagemagick/row-validation-output/case-039/runs/20260603T131543Z.stderr.txt`
- Reproduction run log: `/home/kery-qi/yf/imagemagick/row-validation-output/case-039/runs/20260603T131601Z.stderr.txt`
- Exit code: 1 in both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `../coders/ps.c:693:28: runtime error: 1e+20 is outside the range of representable values of type 'long'`
- Relevant stack/source frames: `ReadPSImage` at `/home/kery-qi/yf/imagemagick/build/../coders/ps.c:693:28`, then `ReadImage` at `MagickCore/constitute.c:736:15`, `ReadStream`, `PingImage`, `PingImages`, and `IdentifyImageCommand`.
- Additional relevant excerpt: `../coders/ps.c:695:29: runtime error: 1e+20 is outside the range of representable values of type 'long'`
- Source link: [coders/ps.c](/home/kery-qi/yf/imagemagick/coders/ps.c:693)

## Reasoning

The EPS input sets `%%BoundingBox` and `%%HiResBoundingBox` to `0 0 100000000000000000000 100000000000000000000`. `ReadPSInfo` parses those values into `info.bounds`. In `ReadPSImage`, the bounding-box dimensions are multiplied by the image resolution and then cast through `ssize_t` while assigning `page.width` and `page.height`. UBSan reports that the resulting `1e+20` value is outside the representable range of `long`, with stack frames directly in the suspected `ReadPSImage` function. The same sanitizer diagnostic was reproduced in two executable runs captured by the validation helper.

## Limitations

The build also reports an unrelated UBSan function-pointer-type issue in `MagickCore/splay-tree.c` during option cloning. The confirming runs use `halt_on_error=0` to continue past that unrelated diagnostic and reach the target PS decoder. Ghostscript later rejects the huge page size, but the target UBSan report occurs before that delegate failure and is tied to `coders/ps.c`.

## Remediation Hint

Validate bounding-box-derived page dimensions before casting to signed integer types. Reject non-finite values, negative dimensions, and values larger than `SSIZE_MAX` or the project resource limits before assigning `page.width` and `page.height`.
