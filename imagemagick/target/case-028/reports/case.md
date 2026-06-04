# case-028 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reports direct leaks allocated in `WriteOneJNGImage`.
- Reason: The executable PoC forces the JNG writer's temporary JPEG `OpenBlob` call to fail after `jpeg_image_info` and `jpeg_image` have been allocated. The error path returns through `ThrowWriterException` at `coders/png.c:12722`, which closes only the outer blob and does not destroy those local allocations.

## Target

- Repository: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- Worktree dirty at init: `true`
- Binary: `/home/kery-qi/yf/imagemagick/build/utilities`
- Binary SHA-256: unavailable because the provided binary path is a directory
- Confirming executable: `/home/kery-qi/yf/imagemagick/build/utilities/magick`
- Underlying ELF: `/home/kery-qi/yf/imagemagick/build/utilities/.libs/magick`
- Underlying ELF SHA-256: `ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8`
- Sanitizer family: ASan build with LeakSanitizer enabled; UBSan is also present in the build.

## Validation Mode

- Mode: executable-poc
- Mode reason: `WriteOneJNGImage` is registered as the JNG encoder and is reached by the sanitizer-built `magick` executable when writing a `JNG:` output.
- Confirming target: `/home/kery-qi/yf/imagemagick/build/utilities/magick`
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: not applicable; the executable reaches the vulnerable JNG writer directly.
- Related library: not applicable
- Related library API/entrypoint: not applicable
- Harness design rationale: not applicable
- Harness evidence role: not applicable

## Workspace

- Output directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028`
- Workspace directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/workspace`
- Build directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/build`
- PoC directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/pocs`
- Input directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/inputs`
- Run directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/runs`
- Artifact directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/artifacts`
- Shared read-only artifacts: source checkout and sanitizer build under `/home/kery-qi/yf/imagemagick`

## Case

- ID: `case-028`
- File: `coders/png.c`
- Function: `WriteOneJNGImage`
- Type: `Memory Leak`
- Notes: CSV row 28, no extra notes

## PoC

- Files: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/pocs/run_poc.sh`
- Generated input: no separate input file; the executable uses ImageMagick's `xc:red` pseudo-image.
- Exact command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --enable-leaks --out /home/kery-qi/yf/imagemagick/row-validation-output/case-028 --cwd /home/kery-qi/yf/imagemagick/row-validation-output/case-028 --timeout 30 -- /home/kery-qi/yf/imagemagick/row-validation-output/case-028/pocs/run_poc.sh`
- PoC behavior: creates `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/tmp/unwritable-cwd` with mode `0555`, sets `MAGICK_TEMPORARY_PATH` and `MAGICK_TMPDIR` to a nonexistent directory, then runs `magick -size 1x1 xc:red JNG:/home/kery-qi/yf/imagemagick/row-validation-output/case-028/tmp/poc-fail-temp.jng` from the non-writable cwd.
- Working directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028`
- Environment: `ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1`, `LSAN_OPTIONS=detect_leaks=1:report_objects=1`, `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`, plus the temporary-path variables above.
- Timeout: 30 seconds

## Evidence

- Confirming run logs: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/runs/20260603T123649Z.stderr.txt` and `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/runs/20260603T123654Z.stderr.txt`
- Confirming run JSON: `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/runs/20260603T123649Z.run.json` and `/home/kery-qi/yf/imagemagick/row-validation-output/case-028/runs/20260603T123654Z.run.json`
- Exit code: 1 in both confirming runs
- Sanitizer kind: LeakSanitizer, reported by AddressSanitizer runtime
- Relevant excerpt: `ERROR: LeakSanitizer: detected memory leaks`
- Error-path excerpt: `UnableToOpenBlob 'magick-...' Permission denied` followed by `MemoryAllocationFailed ... @ error/png.c/WriteOneJNGImage/12722`
- Top relevant stack frames:
  - `CloneImageInfo` -> `WriteOneJNGImage /home/kery-qi/yf/imagemagick/build/../coders/png.c:12693`
  - `CloneImage` -> `WriteOneJNGImage /home/kery-qi/yf/imagemagick/build/../coders/png.c:12701`
  - `WriteOneJNGImage` -> `WriteJNGImage /home/kery-qi/yf/imagemagick/build/../coders/png.c:12841`
  - `WriteJNGImage` -> `WriteImage /home/kery-qi/yf/imagemagick/build/../MagickCore/constitute.c:1342`
- Source link: `coders/png.c:12693` allocates `jpeg_image_info`, `coders/png.c:12701` allocates `jpeg_image`, `coders/png.c:12713` calls `OpenBlob`, and `coders/png.c:12722` returns through `ThrowWriterException` without destroying the local objects.
- Reproduction count: two scripted confirming runs reproduced the LeakSanitizer report. Six total captured runs exist, including exploratory probes.

## Reasoning

This confirms the row. The suspected function is reached by the real sanitizer-built executable through JNG output. The PoC makes `AcquireUniqueFilename` fall back to a relative `magick-*` temporary filename and runs from a non-writable directory, causing the inner JPEG `OpenBlob` at `coders/png.c:12713` to fail. At that point, `jpeg_image_info` from `CloneImageInfo` and `jpeg_image` from `CloneImage` are live. The subsequent `ThrowWriterException` at `coders/png.c:12722` closes the outer image blob and returns `MagickFalse`, but it does not call `DestroyImageInfo(jpeg_image_info)` or `DestroyImage(jpeg_image)`. LeakSanitizer reports direct leaks with stack frames pointing to both allocations inside `WriteOneJNGImage`.

The logs also contain unrelated UBSan function-pointer diagnostics from `MagickCore/splay-tree.c` during general option/image setup. Those diagnostics are not used as evidence for this case. The confirming evidence is the LSan leak stack tied to `coders/png.c` and `WriteOneJNGImage`.

## Limitations

The PoC validates the temporary-file failure path for opaque JNG output. It does not attempt every earlier error path in `WriteOneJNGImage`, such as transparent alpha blob creation failures. The target was initialized with the user-provided binary directory, so the directory itself has no SHA-256; the report records the hash of the underlying executable ELF used by the wrapper.

## Remediation Hint

Before `ThrowWriterException` at the failed final `OpenBlob` path, release local ownership: destroy `jpeg_image` if non-null, relinquish any unique filename if acquired, destroy `jpeg_image_info`, and relinquish `blob` if that path can hold one. A local cleanup label for `WriteOneJNGImage` would reduce the risk of similar leaks on future error exits.
