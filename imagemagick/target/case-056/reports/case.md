# case-056 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reports leaked allocations from `CloneImage()` called by `WriteGROUP4Image()` in `coders/tiff.c:2636`.
- Reason: The executable PoC forces `fdopen()` failure for the temporary `magick-*` file after `huffman_image=CloneImage(...)`; the error path at `coders/tiff.c:2647-2651` returns without destroying `huffman_image`.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/imagemagick/build/utilities (orchestrator input directory); confirming executable: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Binary SHA-256: wrapper /home/kery-qi/yf/imagemagick/build/utilities/magick = 6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4; real ELF /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick = ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- Sanitizer family: ASan/LSan and UBSan build, configured with `-fsanitize=address,undefined`; leak detection enabled for confirming runs with `--enable-leaks`.

## Validation Mode

- Mode: executable-poc
- Mode reason: `WriteGROUP4Image` is registered as the `GROUP4` encoder and is reachable through the built ImageMagick CLI by writing a `GROUP4:` output. The final proof therefore runs the sanitizer-built executable, not a direct API harness.
- Confirming target: /home/kery-qi/yf/imagemagick/build/utilities/magick invoked by /home/kery-qi/yf/imagemagick/row-validation-output/case-056/pocs/run_group4_temp_failure.sh
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: not applicable; confirmation uses the ImageMagick executable path.
- Related library: not applicable
- Related library API/entrypoint: not applicable
- Harness design rationale: not applicable
- Harness evidence role: not applicable

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-056
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/artifacts
- Shared read-only artifacts: source checkout and sanitizer build under /home/kery-qi/yf/imagemagick

## Case

- ID: case-056
- File: coders/tiff.c
- Function: WriteGROUP4Image
- Type: Memory Leak
- Notes: CSV row 56, no extra user-provided notes.

## PoC

- Files: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/pocs/run_group4_temp_failure.sh; /home/kery-qi/yf/imagemagick/row-validation-output/case-056/pocs/fail_magick_temp_fdopen.c; /home/kery-qi/yf/imagemagick/row-validation-output/case-056/build/fail_magick_temp_fdopen.so; /home/kery-qi/yf/imagemagick/row-validation-output/case-056/inputs/config/policy.xml; /home/kery-qi/yf/imagemagick/row-validation-output/case-056/inputs/not-a-directory.tmp
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/imagemagick/row-validation-output/case-056 --cwd /home/kery-qi/yf/imagemagick --timeout 15 --enable-leaks -- /home/kery-qi/yf/imagemagick/row-validation-output/case-056/pocs/run_group4_temp_failure.sh`
- Working directory: /home/kery-qi/yf/imagemagick
- Environment: helper sets `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1` and `LSAN_OPTIONS=detect_leaks=1`; script sets `LD_PRELOAD=/home/kery-qi/yf/imagemagick/row-validation-output/case-056/build/fail_magick_temp_fdopen.so` and `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`.
- Timeout: 15 seconds

The LD_PRELOAD library does not call ImageMagick code. It only returns `NULL` from `fdopen(fd,"wb")` when `/proc/self/fd/<fd>` resolves to an ImageMagick temporary `/magick-*` path, reproducing the `fdopen`/temporary-file error branch in the real executable. The confirming command still drives `WriteGROUP4Image` through the CLI with `-size 1x1 xc:white GROUP4:<output>`.

## Evidence

- Run log: /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs/20260603T164859Z.stderr.txt and /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs/20260603T164946Z.stderr.txt
- Exit code: 134 for both confirming runs
- Sanitizer kind: LSan via ASan leak detection
- Relevant excerpt: `ERROR: LeakSanitizer: detected memory leaks`; `Direct leak of 13512 byte(s) ... CloneImage ... WriteGROUP4Image /home/kery-qi/yf/imagemagick/build/../coders/tiff.c:2636:17`; final summary `AddressSanitizer: 42436 byte(s) leaked in 24 allocation(s).`
- Relevant stack/source frames: `AcquireCriticalMemory` -> `CloneImage` at `MagickCore/image.c:817` -> `WriteGROUP4Image` at `coders/tiff.c:2636` -> `WriteImage` -> `WriteImages` -> `CLINoImageOperator` -> `MagickImageCommand` -> `MagickMain`. The same log also prints `UnableToCreateTemporaryFile ... @ error/tiff.c/WriteGROUP4Image/2650`, matching the unbalanced return path.

Captured runs:

- /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs/20260603T164139Z.run.json: exploratory, exit 0, unrelated UBSan only.
- /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs/20260603T164305Z.run.json: exploratory, exit 0, unrelated UBSan only.
- /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs/20260603T164553Z.run.json: exploratory, exit 0, unrelated UBSan only.
- /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs/20260603T164859Z.run.json: confirming, exit 134, ASan/LSan leak detected.
- /home/kery-qi/yf/imagemagick/row-validation-output/case-056/runs/20260603T164946Z.run.json: confirming, exit 134, ASan/LSan leak detected.

## Reasoning

The source allocates `huffman_image` at `coders/tiff.c:2636`. If `AcquireUniqueFileResource()` or the following `fdopen()` fails, the function throws `UnableToCreateTemporaryFile` and returns at `coders/tiff.c:2647-2651` without calling `DestroyImage(huffman_image)` or closing the already opened output blob. The PoC forces exactly that `fdopen()` failure while running the real `magick` executable through the `GROUP4:` encoder. LSan then reports a direct leak from `CloneImage()` with `WriteGROUP4Image` in the allocation stack, so the CSV memory-leak hypothesis is confirmed.

## Limitations

The failure condition is fault-injected with LD_PRELOAD because normal environment and policy attempts did not make `AcquireUniqueFileResource()` fail in this build before the writer succeeded. The evidence still comes from the sanitizer-built executable and the stack reaches the suspected function. The logs include unrelated UBSan function-pointer-type reports in `MagickCore/splay-tree.c`; those are not used as confirmation for this case.

## Remediation Hint

On the `unique_file == -1 || file == NULL` branch in `WriteGROUP4Image`, release the cloned image before returning, and close/relinquish the temporary file descriptor/resource when applicable. A minimal source-level fix should add `huffman_image=DestroyImage(huffman_image)` and handle `unique_file` cleanup before `return(MagickFalse)`.
