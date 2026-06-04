# case-033 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reported a leak from `CloneDrawInfo` reached through `RenderHoughLines`.
- Reason: the PoC drives the sanitized `magick` executable through `HoughLineImage`; a width resource limit makes `SetImageExtent` fail after `draw_info=CloneDrawInfo(...)`, and the error return at `MagickCore/feature.c:1803` skips `DestroyDrawInfo`.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/imagemagick/build/utilities
- Confirming executable: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Real ELF executable: /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick
- Real ELF SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- MagickCore shared library: /home/kery-qi/yf/imagemagick/build/MagickCore/.libs/libMagickCore-7.Q16HDRI.so.10
- MagickCore shared library SHA-256: 5298ad45a7870b7cc90863faaa8752d3745d859c0cd24138180b08cd2cb45d31
- Sanitizer family: ASan build with LeakSanitizer enabled for the PoC; UBSan also emits unrelated startup diagnostics.

## Validation Mode

- Mode: executable-poc
- Mode reason: the suspected code is in MagickCore but is reachable from the provided sanitized ImageMagick utility through the documented `-hough-lines` CLI operation, so confirmation used the real executable path.
- Confirming target: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not applicable; the executable directly reaches the target path.
- Related library: Not applicable for confirmation; the executed path dynamically links MagickCore.
- Related library API/entrypoint: `HoughLineImage` is the MagickCore API called by the CLI before `RenderHoughLines`.
- Harness design rationale: Not applicable; the PoC is a shell script that invokes the sanitized executable.
- Harness evidence role: No harness evidence was used.

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-033
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/artifacts
- Shared read-only artifacts: repository checkout and sanitizer build under /home/kery-qi/yf/imagemagick/build

## Case

- ID: case-033
- File: MagickCore/feature.c
- Function: RenderHoughLines
- Type: Memory Leak
- Notes: CSV row 33 supplied only the file, function, id, and type.

## PoC

- Files: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/inputs/one-white.ppm; /home/kery-qi/yf/imagemagick/row-validation-output/case-033/pocs/run-hough-width-limit.sh
- Input SHA-256: 064ea70c5ca111e4e9b50fb256594110f669a1339c4ccf067aa6f3970a827976
- PoC script SHA-256: fd09652e920b9248c58e6c1ca969b8a56778525ace0bfe94073a28d55caf1f50
- Command: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/pocs/run-hough-width-limit.sh
- Expanded command: `ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1 LSAN_OPTIONS=detect_leaks=1:exitcode=23 UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 /home/kery-qi/yf/imagemagick/build/utilities/magick /home/kery-qi/yf/imagemagick/row-validation-output/case-033/inputs/one-white.ppm -limit width 0 -hough-lines 9x9+1 null:`
- Working directory: /home/kery-qi/yf/imagemagick
- Environment: the script overrides the helper's leak-disabled defaults with `detect_leaks=1`; `UBSAN_OPTIONS=halt_on_error=0` allows unrelated UBSan reports to continue until LSan runs at process exit.
- Timeout: 20 seconds

## Evidence

- Confirming run logs: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/runs/20260603T130923Z.stderr.txt and /home/kery-qi/yf/imagemagick/row-validation-output/case-033/runs/20260603T130928Z.stderr.txt
- Confirming run JSON: /home/kery-qi/yf/imagemagick/row-validation-output/case-033/runs/20260603T130923Z.run.json and /home/kery-qi/yf/imagemagick/row-validation-output/case-033/runs/20260603T130928Z.run.json
- Exit code: 23 for both confirming runs, from `LSAN_OPTIONS=exitcode=23`
- Sanitizer kind: LeakSanitizer, reported through AddressSanitizer
- Relevant excerpt: `ERROR: LeakSanitizer: detected memory leaks`; `Direct leak of 1136 byte(s)`; `SUMMARY: AddressSanitizer: 14160 byte(s) leaked in 2 allocation(s).`
- Relevant stack/source frames: `CloneDrawInfo` at MagickCore/draw.c:279, `RenderHoughLines` at MagickCore/feature.c:1794, `HoughLineImage` at MagickCore/feature.c:2098, `CLISimpleOperatorImage` at MagickWand/operation.c:2560.
- Source link to suspected code: MagickCore/feature.c:1794 allocates `draw_info`; MagickCore/feature.c:1801 calls `SetImageExtent`; MagickCore/feature.c:1803 returns `DestroyImageList(image)` without destroying `draw_info`.
- Reproduction count: five captured helper runs total; the final two runs are the confirming LSan reproductions after overriding UBSan continuation in the PoC script.

## Reasoning

The one-pixel PPM is loaded before the limit is applied. The command then sets `-limit width 0` and invokes `-hough-lines 9x9+1`, which reaches `HoughLineImage` and then `RenderHoughLines`. Inside `RenderHoughLines`, `CloneDrawInfo` allocates `draw_info` before `SetImageExtent`. The width limit makes `SetImageExtent` fail through the pixel-cache width/height check, producing the `WidthOrHeightExceedsLimit` error. The function immediately returns `DestroyImageList(image)` at `feature.c:1803`, leaving `draw_info` and its owned `ImageInfo` allocation unreleased. LSan reports exactly that allocation chain, so the memory leak hypothesis is confirmed.

The unrelated UBSan function-pointer diagnostics appear while ImageMagick clones option trees during input loading. They are not used as confirmation for this case, and the PoC explicitly lets execution continue so the target LSan check runs.

## Limitations

The proof uses a resource-limit-induced error branch rather than a normal successful Hough render. That is appropriate for a leak in cleanup/error handling, but it does not show a leak on the success path. The initialized binary path is a directory, so the report records the actual wrapper and ELF executable hashes separately.

## Remediation Hint

Destroy `draw_info` before each post-`CloneDrawInfo` early return in `RenderHoughLines`, including the `SetImageExtent` and `SetImageBackgroundColor` failure branches. A single cleanup label after `CloneDrawInfo` would reduce the chance of another missed owner release.
