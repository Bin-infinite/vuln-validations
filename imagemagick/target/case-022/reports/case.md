# case-022 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer / AddressSanitizer reported leaked allocations from `AcquireQuantumInfo`, called by `WriteMIFFImage`.
- Reason: The sanitizer-built ImageMagick executable reaches `coders/miff.c:WriteMIFFImage`, allocates `quantum_info` at line 2120, then fails the later `compress_pixels` allocation at line 2190 under a 16 MiB max-memory-request policy. `ThrowWriterException` returns without destroying `quantum_info`, and both captured runs report the same leak stack.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/imagemagick/build/utilities
- Confirming executable: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Runtime ELF: /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick
- Binary SHA-256: 6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4
- Runtime ELF SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- Sanitizer family: ASan with LeakSanitizer; UBSan is also present in the build but the relevant finding is LSan.

## Validation Mode

- Mode: executable-poc
- Mode reason: `WriteMIFFImage` is the registered MIFF encoder and is reached through the ImageMagick command-line write path. The provided sanitizer target is the utilities directory containing the `magick` executable, so confirmation must come from running that executable.
- Confirming target: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not applicable; the real CLI can drive the MIFF encoder directly.
- Related library: Not applicable
- Related library API/entrypoint: Not applicable
- Harness design rationale: Not applicable
- Harness evidence role: Not applicable

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-022
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/artifacts
- Shared read-only artifacts: source checkout and sanitizer build under /home/kery-qi/yf/imagemagick

## Case

- ID: case-022
- File: coders/miff.c
- Function: WriteMIFFImage
- Type: Memory Leak
- Notes: CSV row 22 from /home/kery-qi/yf/imagemagick/imagemagick.csv

## PoC

- Files: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/pocs/run_poc.sh; /home/kery-qi/yf/imagemagick/row-validation-output/case-022/inputs/policy-16m/policy.xml
- PoC SHA-256: run_poc.sh 75bc8fee01e2fb178f590a536eb4f2b1363aaf8c0f31e95839d6fe30bf860485; policy.xml 79c23bc809da2c8da916b3d8d909683c699cc6b62415ee8d25ff84cbba9168dd
- Command: `row-validation-output/case-022/pocs/run_poc.sh`
- Effective executable command: `/home/kery-qi/yf/imagemagick/build/utilities/magick -size 2800000x1 xc:red MIFF:/home/kery-qi/yf/imagemagick/row-validation-output/case-022/tmp/poc-2800000x1.miff`
- Working directory: /home/kery-qi/yf/imagemagick
- Environment: `MAGICK_CONFIGURE_PATH=/home/kery-qi/yf/imagemagick/row-validation-output/case-022/inputs/policy-16m`; `ASAN_OPTIONS=detect_leaks=1:halt_on_error=0:abort_on_error=0:symbolize=1:allocator_may_return_null=1`; `LSAN_OPTIONS=detect_leaks=1`; `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=0:silence_unsigned_overflow=1`
- Timeout: 30 seconds

## Evidence

- Run logs: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/runs/20260603T173825Z.stderr.txt; /home/kery-qi/yf/imagemagick/row-validation-output/case-022/runs/20260603T173829Z.stderr.txt
- Run JSON: /home/kery-qi/yf/imagemagick/row-validation-output/case-022/runs/20260603T173825Z.run.json; /home/kery-qi/yf/imagemagick/row-validation-output/case-022/runs/20260603T173829Z.run.json
- Run count: 2
- Exit code: 1 in both confirming runs
- Sanitizer kind: LSan reported through AddressSanitizer
- Relevant excerpt: `MemoryAllocationFailed ... @ error/miff.c/WriteMIFFImage/2190`; `ERROR: LeakSanitizer: detected memory leaks`; `SUMMARY: AddressSanitizer: 4352 byte(s) leaked in 4 allocation(s).`
- Relevant stack/source frames: `AcquireQuantumInfo` at /home/kery-qi/yf/imagemagick/build/../MagickCore/quantum.c:119; `WriteMIFFImage` at /home/kery-qi/yf/imagemagick/build/../coders/miff.c:2120; `WriteImage` at /home/kery-qi/yf/imagemagick/build/../MagickCore/constitute.c:1342.
- Source link: /home/kery-qi/yf/imagemagick/coders/miff.c lines 2120 and 2190.

## Reasoning

The MIFF writer allocates `quantum_info` with `AcquireQuantumInfo(image_info,image)` at `coders/miff.c:2120`. It then computes a per-row compression buffer size and calls `AcquireQuantumMemory(length, sizeof(*compress_pixels))` at line 2187. The PoC sets ImageMagick policy `system:max-memory-request` to 16 MiB and asks the executable to write a `2800000x1` red MIFF image, making the later `compress_pixels` request exceed that policy while the earlier `QuantumInfo` allocations succeed.

When `compress_pixels` is NULL, line 2190 invokes `ThrowWriterException`. The macro closes the blob and returns `MagickFalse`; it does not destroy `quantum_info`. LeakSanitizer reports a direct leak of the `QuantumInfo` allocation and indirect leaks from its owned fields, with the stack pointing through `WriteMIFFImage`. This validates the CSV hypothesis as a memory leak in the target function.

The stderr also contains startup UBSan warnings from `MagickCore/splay-tree.c`; those are unrelated to the memory-leak verdict because the confirming evidence is the LSan leak report tied to `coders/miff.c:WriteMIFFImage`.

## Limitations

The PoC uses a local policy file to deterministically trigger the allocation-failure edge path. This validates cleanup behavior on that error path, not normal successful MIFF output. The initialized manifest records the provided binary path as the utilities directory, so this report also records the actual `magick` executable and libtool runtime ELF used for confirmation.

## Remediation Hint

Before `ThrowWriterException` at `coders/miff.c:2190`, destroy `quantum_info` and release any allocations already acquired in the current image iteration. A local cleanup label for the writer loop would reduce the chance of similar leaks on future error exits.
