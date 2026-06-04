# case-026 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LSan/ASan leak report in two repeated executable runs.
- Reason: The sanitizer-built `magick` executable reaches `TIFFWritePhotoshopLayers` through TIFF output with `-define tiff:write-layers=true`, and LeakSanitizer reports leaked allocations whose stack includes `CloneImage` at `MagickCore/image.c:817` called by `TIFFWritePhotoshopLayers` at `coders/tiff.c:3179`, then `WriteTIFFImage` at `coders/tiff.c:4013`.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/imagemagick/build/utilities
- Binary SHA-256: directory input; wrapper `/home/kery-qi/yf/imagemagick/build/utilities/magick` sha256 `6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4`; real executable `/home/kery-qi/yf/imagemagick/build/utilities/.libs/magick` sha256 `ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8`.
- Sanitizer family: AddressSanitizer with LeakSanitizer enabled; UBSan is also present in the build.

## Validation Mode

- Mode: executable-poc
- Mode reason: `coders/tiff.c` is compiled into ImageMagick's normal TIFF writer and is reachable from the provided sanitizer-built `magick` utility. The validation-mode constraint therefore requires confirmation by running the executable, not a self-written harness.
- Confirming target: `/home/kery-qi/yf/imagemagick/build/utilities/magick` libtool wrapper, which executes `/home/kery-qi/yf/imagemagick/build/utilities/.libs/magick`.
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: Not applicable; the executable directly exercises the vulnerable TIFF writer path.
- Related library: Not applicable for this executable-poc validation.
- Related library API/entrypoint: Not applicable.
- Harness design rationale: Not applicable.
- Harness evidence role: Not applicable.

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-026
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-026/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-026/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-026/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-026/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-026/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-026/artifacts
- Shared read-only artifacts: repository checkout `/home/kery-qi/yf/imagemagick` and sanitizer build `/home/kery-qi/yf/imagemagick/build`.

## Case

- ID: case-026
- File: coders/tiff.c
- Function: TIFFWritePhotoshopLayers
- Type: Memory Leak
- Notes: 

## PoC

- Files: `/home/kery-qi/yf/imagemagick/row-validation-output/case-026/pocs/run_case_026.sh`; no static input file is needed because the PoC uses ImageMagick's built-in `xc:red` image source and writes the generated TIFF under the case `tmp/` directory.
- Command: `bash -lc 'rm -f /home/kery-qi/yf/imagemagick/row-validation-output/case-026/tmp/poc_single.tiff; UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1 LSAN_OPTIONS=detect_leaks=1 /home/kery-qi/yf/imagemagick/build/utilities/magick -size 1x1 xc:red -define tiff:write-layers=true /home/kery-qi/yf/imagemagick/row-validation-output/case-026/tmp/poc_single.tiff'`
- Working directory: `/home/kery-qi/yf/imagemagick`
- Environment: ASAN_OPTIONS/UBSAN_OPTIONS/MSAN_OPTIONS/TSAN_OPTIONS/LSAN_OPTIONS captured in run JSON
- Timeout: 30 seconds for confirming runs; LeakSanitizer explicitly enabled. UBSan was set to non-fatal inside the command so an unrelated function-pointer-type UBSan report in option cloning would not prevent exit-time leak checking.

## Evidence

- Run log: `/home/kery-qi/yf/imagemagick/row-validation-output/case-026/runs/20260603T123342Z.stderr.txt` and repeated in `/home/kery-qi/yf/imagemagick/row-validation-output/case-026/runs/20260603T123428Z.stderr.txt`.
- Exit code: 1 for each leak-enabled confirming run, due to LeakSanitizer reporting leaks.
- Sanitizer kind: LeakSanitizer reported through AddressSanitizer.
- Relevant excerpt: `ERROR: LeakSanitizer: detected memory leaks`; `Direct leak of 13512 byte(s) in 1 object(s)`; `SUMMARY: AddressSanitizer: 42643 byte(s) leaked in 29 allocation(s).`
- Relevant stack/source frames: `CloneImage` at `/home/kery-qi/yf/imagemagick/build/../MagickCore/image.c:817`; `TIFFWritePhotoshopLayers` at `/home/kery-qi/yf/imagemagick/build/../coders/tiff.c:3179`; `WriteTIFFImage` at `/home/kery-qi/yf/imagemagick/build/../coders/tiff.c:4013`; `WriteImage` at `/home/kery-qi/yf/imagemagick/build/../MagickCore/constitute.c:1342`.

## Reasoning

The PoC writes a one-pixel TIFF while setting `tiff:write-layers=true`. In `WriteTIFFImage`, that option calls `TIFFWritePhotoshopLayers`. The function allocates `base_image` with `CloneImage(image,0,0,MagickFalse,exception)` at line 3179, later closes blobs in the `base_image` list, destroys `clone_info` and `custom_stream`, then returns without destroying `base_image`. LeakSanitizer's direct leak stack starts at the `CloneImage` allocation and includes the suspected function and the TIFF writer caller. The same leak summary and stack were reproduced in two leak-enabled runs of the provided executable. An unrelated UBSan function-pointer-type warning appears earlier in generic splay-tree option cloning; it is not the basis for this verdict and was made non-fatal only to allow LSan to run at process exit.

## Limitations

The command uses ImageMagick's generated `xc:red` input rather than a saved image fixture; this is intentional to keep the executable PoC minimal and deterministic. The build also emits an unrelated UBSan warning and a `colors.xml` configure warning in this environment, but the leak evidence is tied to the suspected TIFF writer stack. The provided binary argument was a directory, so the report records both the wrapper and real executable hashes.

## Remediation Hint

Ensure the successful cleanup path destroys the cloned `base_image` image/list after closing its blobs, while preserving ownership of the Photoshop layer profile that is attached to the original image on success. Audit the early `ThrowBinaryException` paths for consistent cleanup after any ownership changes.
