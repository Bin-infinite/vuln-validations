# case-017 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reports 4,352 bytes leaked in 4 allocations.
- Reason: The executable PoC reaches `coders/miff.c:WriteMIFFImage`, forces `AcquireQuantumMemory` for `compress_pixels` to fail at `coders/miff.c:2190`, and LSan shows the unreleased `QuantumInfo` allocation made at `coders/miff.c:2120`.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/imagemagick/build/utilities
- Executed sanitizer binary: /home/kery-qi/yf/imagemagick/build/utilities/magick, resolving through libtool to /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick
- Binary SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- Related library SHA-256: /home/kery-qi/yf/imagemagick/build/MagickCore/.libs/libMagickCore-7.Q16HDRI.so.10.0.2 = 5298ad45a7870b7cc90863faaa8752d3745d859c0cd24138180b08cd2cb45d31
- Sanitizer family: ASan/LSan build; UBSan is also enabled in this build and emits unrelated nonfatal function-pointer diagnostics during CLI processing.

## Validation Mode

- Mode: executable-poc
- Mode reason: `WriteMIFFImage` is the MIFF encoder registered in `RegisterMIFFImage` and is reached by the provided `magick` executable when writing a `.miff` output file.
- Confirming target: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not used; the real sanitizer-built executable can drive the MIFF writer directly.
- Related library: Not used
- Related library API/entrypoint: Not used
- Harness design rationale: Not used
- Harness evidence role: Not used

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-017
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/imagemagick and /home/kery-qi/yf/imagemagick/build

## Case

- ID: case-017
- File: coders/miff.c
- Function: WriteMIFFImage
- Type: Memory Leak
- Notes: CSV row 17 only.

## PoC

- Files: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/pocs/run_case.sh; /home/kery-qi/yf/imagemagick/row-validation-output/case-017/inputs/policy.xml
- Policy SHA-256: 79c23bc809da2c8da916b3d8d909683c699cc6b62415ee8d25ff84cbba9168dd
- Command: UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/imagemagick/row-validation-output/case-017 --cwd /home/kery-qi/yf/imagemagick --timeout 25 --enable-leaks -- /home/kery-qi/yf/imagemagick/row-validation-output/case-017/pocs/run_case.sh
- Working directory: /home/kery-qi/yf/imagemagick
- Environment: Helper captured ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1, LSAN_OPTIONS=detect_leaks=1, and UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1:halt_on_error=0:print_stacktrace=1. The PoC script exports MAGICK_CONFIGURE_PATH=/home/kery-qi/yf/imagemagick/row-validation-output/case-017/inputs.
- Timeout: 25 seconds
- Input construction: The script creates a generated `xc:red` image with dimensions 6000000x1 and writes it as `/home/kery-qi/yf/imagemagick/row-validation-output/case-017/tmp/poc-wide-row.miff`. The case-local policy caps `system:max-memory-request` at 16 MiB so the MIFF row-compression buffer request at `coders/miff.c:2187` fails after `AcquireQuantumInfo` succeeds.

## Evidence

- Run log: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/runs/20260603T172820Z.stderr.txt
- Repeat run log: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/runs/20260603T172845Z.stderr.txt
- Run JSON: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/runs/20260603T172820Z.run.json
- Repeat run JSON: /home/kery-qi/yf/imagemagick/row-validation-output/case-017/runs/20260603T172845Z.run.json
- Exit code: 134 in both script-based confirming runs
- Sanitizer kind: LSan via ASan runtime
- Relevant excerpt: `magick: MemoryAllocationFailed ... @ error/miff.c/WriteMIFFImage/2190.` followed by `ERROR: LeakSanitizer: detected memory leaks` and `SUMMARY: AddressSanitizer: 4352 byte(s) leaked in 4 allocation(s).`
- Relevant stack/source frames: `AcquireQuantumInfo` at `MagickCore/quantum.c:119`, `WriteMIFFImage` at `coders/miff.c:2120`, `WriteImage` at `MagickCore/constitute.c:1342`, `WriteImages` at `MagickCore/constitute.c:1564`, and `CLINoImageOperator` at `MagickWand/operation.c:4993`.
- Source link: /home/kery-qi/yf/imagemagick/coders/miff.c:2120 allocates `quantum_info`; /home/kery-qi/yf/imagemagick/coders/miff.c:2187 allocates `compress_pixels`; /home/kery-qi/yf/imagemagick/coders/miff.c:2190 throws on failure; normal cleanup at /home/kery-qi/yf/imagemagick/coders/miff.c:2851 is bypassed.
- Reproduction count: Two script-based confirming runs, plus an earlier equivalent policy run, reproduced the same LSan finding. A baseline one-pixel MIFF write under leak detection exited without LSan leaks.

## Reasoning

The report validates the memory-leak hypothesis. `WriteMIFFImage` allocates `quantum_info` at line 2120, then computes a row compression buffer size from `packet_size * image->columns`. With a 6,000,000-column direct-class row and a 16 MiB max single-allocation policy, `AcquireQuantumMemory` for `compress_pixels` returns NULL. The code then calls `ThrowWriterException` at line 2190, which exits the writer before the normal cleanup block at lines 2851-2852. LSan reports the leaked allocation with a direct stack through `AcquireQuantumInfo` and `WriteMIFFImage`, matching the suspected file and function.

The unrelated UBSan function-pointer diagnostics in `MagickCore/splay-tree.c` are present in both successful and failing CLI runs and are not used as confirmation. They were made nonfatal so LSan could evaluate process exit.

## Limitations

The trigger uses a local ImageMagick policy to force a deterministic allocation failure instead of relying on host memory exhaustion. This is appropriate for validating the error-path leak but does not estimate impact in default policy configurations.

## Remediation Hint

Before `ThrowWriterException` at the `compress_pixels == NULL` branch, destroy `quantum_info`, or convert the writer to a single cleanup path that releases `quantum_info` and `compress_pixels` on all exits after allocation.
