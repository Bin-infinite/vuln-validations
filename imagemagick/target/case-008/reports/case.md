# case-008 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported a float-to-signed-integer conversion overflow at `../coders/xcf.c:756:15` in `load_level`.
- Reason: A crafted XCF v004 file drives the provided sanitizer-built `magick` executable through the XCF reader to `load_level`, where a zero next-tile offset makes the code compute `offset + TILE_WIDTH * TILE_WIDTH * 4 * 1.5` using a first tile offset near `INT64_MAX`. UBSan reports that the resulting double value is outside the range of `long long`.

## Target

- Repository: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- Worktree dirty at init: `true`
- Binary provided: `/home/kery-qi/yf/imagemagick/build/utilities`
- Confirming executable: `/home/kery-qi/yf/imagemagick/build/utilities/magick`
- Real executable SHA-256: `ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8`
- Sanitizer family: ASan and UBSan build; UBSan evidence used.

## Validation Mode

- Mode: executable-poc
- Mode reason: `coders/xcf.c` is compiled into the ImageMagick command-line executable through MagickCore, and the suspected parser path is reachable by giving `magick identify` an XCF input file.
- Confirming target: `/home/kery-qi/yf/imagemagick/build/utilities/magick identify INPUT.xcf`
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: no harness was needed because the executable reaches the vulnerable reader through its normal file input surface.
- Related library: MagickCore XCF coder, linked into the provided executable.
- Related library API/entrypoint: executable entrypoint `magick identify`; internal reader path `ReadXCFImage -> ReadOneLayer -> load_hierarchy -> load_level`.
- Harness design rationale: no harness was written; the PoC is a generated XCF file plus an executable run script.
- Harness evidence role: no harness evidence was used.

## Workspace

- Output directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008`
- Workspace directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/workspace`
- Build directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/build`
- PoC directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/pocs`
- Input directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/inputs`
- Run directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/runs`
- Artifact directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/artifacts`
- Read-only shared artifacts: repository checkout and sanitizer build under `/home/kery-qi/yf/imagemagick/build`

## Case

- ID: `case-008`
- File: `coders/xcf.c`
- Function: `load_level`
- Vulnerability type: Integer Overflow
- User-provided notes: CSV row 8; no extra notes supplied.

## PoC

- Generator: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/pocs/generate_xcf_overflow.py`
- Run script: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/pocs/run_poc.sh`
- Crafted input: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/inputs/xcf-load-level-offset-overflow.xcf`
- Input SHA-256: `a3bca5cbbc1c6aebe6f46569ac25e0a4a983a66a2f70b80ce8e0646b222f31a3`
- Generator SHA-256: `df48ecac53ac949af94ec3b013f5a93e01c2f92426d7ec1fc366103f02aac31b`
- Exact confirming command: `bash -lc 'UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 ./build/utilities/magick identify /home/kery-qi/yf/imagemagick/row-validation-output/case-008/inputs/xcf-load-level-offset-overflow.xcf'`
- Working directory: `/home/kery-qi/yf/imagemagick`
- Environment options from validator: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Target-process override: `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`
- Timeout: 10 seconds

## Evidence

- Captured runs: 3 total; 2 confirming runs continued past unrelated startup UBSan diagnostics and reached the target line.
- Confirming run 1: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/runs/20260603T120835Z.run.json`
- Confirming stderr 1: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/runs/20260603T120835Z.stderr.txt`
- Confirming run 2: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/runs/20260603T120854Z.run.json`
- Confirming stderr 2: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/runs/20260603T120854Z.stderr.txt`
- Exit code: `1` for both confirming runs.
- Timed out: `false`
- Sanitizer kind: UBSan
- Short sanitizer excerpt: `../coders/xcf.c:756:15: runtime error: 9.22337e+18 is outside the range of representable values of type 'long long'`
- Top relevant stack frames:
  - `load_level /home/kery-qi/yf/imagemagick/build/../coders/xcf.c:756:15`
  - `load_hierarchy /home/kery-qi/yf/imagemagick/build/../coders/xcf.c:869:7`
  - `ReadOneLayer /home/kery-qi/yf/imagemagick/build/../coders/xcf.c:1072:7`
  - `ReadXCFImage /home/kery-qi/yf/imagemagick/build/../coders/xcf.c:1484:20`
  - `ReadImage /home/kery-qi/yf/imagemagick/build/../MagickCore/constitute.c:736:15`
- Source link: `/home/kery-qi/yf/imagemagick/coders/xcf.c:756`

## Reasoning

The validation target is executable-contained parser code, so confirmation uses the sanitizer-built `magick` executable rather than a custom harness. The generated XCF file uses version 4, which makes `GetXCFOffset` read 64-bit offsets. The level record supplies a first tile offset of `0x7ffffffffffff000` and a next tile offset of zero. In `load_level`, the zero next offset selects the fallback calculation at `coders/xcf.c:756`. That calculation converts the large double result back to `MagickOffsetType` (`long long` on this build), and UBSan reports the out-of-range conversion at the suspected function and file. The same target diagnostic reproduced in two captured executable runs.

The runs also show two earlier UBSan reports in `MagickCore/splay-tree.c` for function pointer type mismatch during command startup. Those are unrelated to this CSV row. The confirming command sets `UBSAN_OPTIONS=halt_on_error=0` for the target process so execution can continue to the XCF parser and expose the `load_level` diagnostic.

## Limitations

- The provided binary path in the manifest is a directory; the actual confirming executable is `build/utilities/magick`, with the `.libs/magick` SHA-256 recorded above.
- The crafted input demonstrates the sanitizer-detectable integer conversion overflow, then ImageMagick reports insufficient image data because the huge tile offset cannot be sought in the small PoC file.
- No source fix was applied in this validation task.

## Remediation Hint

Validate tile offsets before arithmetic, reject any first tile offset beyond the blob size, and compute fallback tile lengths with checked integer arithmetic that ensures the result is representable as `MagickOffsetType` before assignment.
