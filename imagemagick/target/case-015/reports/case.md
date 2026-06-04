# case-015 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reports direct and indirect leaks after an executable TIFF write error path.
- Reason: A CLI-controlled TIFF tile geometry forces `GetTIFFInfo()` to fail in `WriteTIFFImage()`. The early `ThrowWriterException` return at `coders/tiff.c:4046` skips cleanup for the already opened `TIFF *` and the acquired `QuantumInfo *`, and LSan reports allocations from `WriteTIFFImage()` in two repeated runs.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: true
- Binary: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Binary SHA-256: 6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4
- Executed ELF: /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick
- Executed ELF SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- Sanitizer family: ASan/LSan build, with UBSan also enabled in the binary.

## Validation Mode

- Mode: executable-poc
- Mode reason: `WriteTIFFImage()` is compiled into the ImageMagick CLI path and is reached by writing a TIFF output with the provided sanitizer-built `magick` executable.
- Confirming target: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: Not used; the executable exposes the vulnerable code through normal TIFF output conversion.
- Related library: Not applicable; confirmation did not use a separate library harness.
- Related library API/entrypoint: Not applicable; confirmation used the `magick` CLI.
- Harness design rationale: Not applicable.
- Harness evidence role: Not applicable.

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/artifacts
- Shared read-only artifacts: repository checkout and sanitizer build under /home/kery-qi/yf/imagemagick

## Case

- ID: case-015
- File: coders/tiff.c
- Function: WriteTIFFImage
- Type: Memory Leak
- Notes: CSV row 15: `{"file":"coders/tiff.c","function":"WriteTIFFImage","id":"case-015","type":"Memory Leak"}`

## PoC

- Files: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/pocs/run_poc.sh
- Command: `./pocs/run_poc.sh`
- Working directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-015
- Environment: helper run with `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1`, `LSAN_OPTIONS=detect_leaks=1`; the script sets `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1` so unrelated UBSan diagnostics do not stop before LSan.
- Timeout: 20 seconds
- Reproducer behavior: writes a generated 1x1 white image as TIFF with `-define tiff:tile-geometry=1000000000x1000000000`, making `GetTIFFInfo()` attempt an impossible tile buffer allocation and return failure.

## Evidence

- Run log: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/runs/20260603T171747Z.stderr.txt
- Run JSON: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/runs/20260603T171747Z.run.json
- Exit code: -6
- Sanitizer kind: LSan
- Relevant excerpt: `LeakSanitizer: detected memory leaks`; `MemoryAllocationFailed ... @ error/tiff.c/WriteTIFFImage/4046`; `SUMMARY: AddressSanitizer: 7225 byte(s) leaked in 12 allocation(s).`
- Relevant stack/source frames: direct leak allocated by `TIFFClientOpen()` in `WriteTIFFImage` at `coders/tiff.c:3482`; direct leak allocated by `AcquireQuantumInfo()` in `WriteTIFFImage` at `coders/tiff.c:3540`; failing early-return site is `coders/tiff.c:4046`.
- Repeat evidence: /home/kery-qi/yf/imagemagick/row-validation-output/case-015/runs/20260603T171634Z.stderr.txt also reports LSan leaks with stacks through `WriteTIFFImage` at the same allocation sites.
- Non-case sanitizer noise: the run also emits an unrelated UBSan function-pointer-type diagnostic in `MagickCore/splay-tree.c` during option cloning. It was made non-fatal and is not used as confirmation for this case.

## Reasoning

The executable PoC reaches the TIFF encoder through normal CLI conversion. `WriteTIFFImage()` opens a libtiff client handle at `coders/tiff.c:3482` and acquires `quantum_info` at `coders/tiff.c:3540`. Later, the oversized `tiff:tile-geometry` option makes `GetTIFFInfo()` fail and `ThrowWriterException(ResourceLimitError,"MemoryAllocationFailed")` returns immediately from `coders/tiff.c:4046`. That macro closes the ImageMagick blob but does not call `TIFFClose(tiff)`, does not call `DestroyQuantumInfo(quantum_info)`, and never reaches the normal cleanup at `coders/tiff.c:4312-4336`. LSan therefore reports the leaked libtiff and QuantumInfo allocations from the suspected function. Because this was reproduced twice by running the sanitizer-built executable, the memory leak is confirmed.

## Limitations

The PoC intentionally drives an error path using an extreme tile geometry rather than producing a valid TIFF. The sanitizer log includes an unrelated UBSan diagnostic before the TIFF write path; it does not affect the LSan leak evidence. The helper workspace also contains an earlier non-confirming run with leak detection disabled, but the confirmed verdict is based on the two leak-enabled runs listed above.

## Remediation Hint

Avoid direct `ThrowWriterException` exits after `TIFFClientOpen()` and `AcquireQuantumInfo()` have succeeded. Convert the `GetTIFFInfo()` failure path, and similar post-allocation error paths, to a common cleanup path that destroys `quantum_info`, destroys any initialized `TIFFInfo`, closes `tiff`, and then closes the blob before returning `MagickFalse`.
