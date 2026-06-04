# case-036 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LSan reports a direct 262144-byte leak allocated in `TransformsRGBImage`.
- Reason: The sanitizer-built `magick` executable reaches `MagickCore/colorspace.c:2427`, then a resource-limited cache conversion fails and the allocated `logmap` is not released before returning.

## Target

- Repository: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- Worktree dirty at init: `true`
- Binary: `/home/kery-qi/yf/imagemagick/build/utilities`
- Executable used: `/home/kery-qi/yf/imagemagick/build/utilities/.libs/magick`
- Executable SHA-256: `ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8`
- Wrapper SHA-256: `6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4`
- MagickCore shared library SHA-256: `5298ad45a7870b7cc90863faaa8752d3745d859c0cd24138180b08cd2cb45d31`
- Sanitizer family: ASan with LeakSanitizer enabled; incidental UBSan diagnostics are present but not used for this verdict.

## Validation Mode

- Mode: executable-poc
- Mode reason: The suspected code is MagickCore library code, but the provided sanitizer target includes the `magick` executable, and the CLI can drive `TransformImageColorspace` into the static `TransformsRGBImage` implementation. Confirmation is therefore based on running the sanitizer-built executable.
- Harness used: no
- Harness necessity: not applicable
- Related library: not applicable
- Related library API/entrypoint: not applicable
- Harness design rationale: not applicable
- Harness evidence role: not applicable

## Workspace

- Output directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036`
- PoC directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/pocs`
- Input directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/inputs`
- Build directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/build`
- Run directory: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/runs`
- Read-only shared artifacts: repository checkout and sanitized build under `/home/kery-qi/yf/imagemagick/build`

## Case

- ID: `case-036`
- File: `MagickCore/colorspace.c`
- Function: `TransformsRGBImage`
- Vulnerability type: Memory Leak
- User-provided notes: none

## PoC

- Input generator: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/pocs/generate_input.sh`
- Reproducer script: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/pocs/run_repro.sh`
- Generated input: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/inputs/palette-2048.gif`
- Input SHA-256: `9a342d22a28bbcd87c7132b0f272152b60f18b28ba6cfa217672c41caf52f943`
- Input properties: `2048x2048`, `PseudoClass`, `sRGB`, 2-color checkerboard GIF
- Confirming command:

```bash
python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --enable-leaks \
  --out /home/kery-qi/yf/imagemagick/row-validation-output/case-036 \
  --cwd /home/kery-qi/yf/imagemagick \
  --timeout 60 \
  -- env UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 \
    ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=1:allocator_may_return_null=1 \
    LSAN_OPTIONS=detect_leaks=1 \
    ./build/utilities/magick \
      /home/kery-qi/yf/imagemagick/row-validation-output/case-036/inputs/palette-2048.gif \
      -set colorspace Log \
      -limit memory 1MiB \
      -limit map 1MiB \
      -limit disk 0 \
      -colorspace sRGB \
      /home/kery-qi/yf/imagemagick/row-validation-output/case-036/tmp/out-setlog-2048.png
```

- Working directory: `/home/kery-qi/yf/imagemagick`
- Environment options: LSan enabled; ASan non-aborting to allow leak reporting; UBSan non-halting because the build emits unrelated function-pointer-type diagnostics while loading image options.
- Timeout: 60 seconds

## Evidence

- Run count: 2 confirming executable runs, plus earlier exploratory runs captured in the same run directory.
- Confirming run 1: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/runs/20260603T130637Z.run.json`
- Confirming run 1 stderr: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/runs/20260603T130637Z.stderr.txt`
- Confirming run 1 exit code: `1`
- Confirming run 2: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/runs/20260603T130658Z.run.json`
- Confirming run 2 stderr: `/home/kery-qi/yf/imagemagick/row-validation-output/case-036/runs/20260603T130658Z.stderr.txt`
- Confirming run 2 exit code: `1`
- Sanitizer kind: LeakSanitizer, reported through AddressSanitizer leak checking.
- Short sanitizer excerpt:

```text
ERROR: LeakSanitizer: detected memory leaks
Direct leak of 262144 byte(s) in 1 object(s) allocated from:
    #1 ... in TransformsRGBImage /home/kery-qi/yf/imagemagick/build/../MagickCore/colorspace.c:2427:26
SUMMARY: AddressSanitizer: 262144 byte(s) leaked in 1 allocation(s).
```

- Top relevant stack frames:

```text
TransformsRGBImage /home/kery-qi/yf/imagemagick/build/../MagickCore/colorspace.c:2427:26
CLISimpleOperatorImage /home/kery-qi/yf/imagemagick/build/../MagickWand/operation.c:2101:18
CLISimpleOperatorImages /home/kery-qi/yf/imagemagick/build/../MagickWand/operation.c:3802:12
CLIOption /home/kery-qi/yf/imagemagick/build/../MagickWand/operation.c:5488:16
MagickImageCommand /home/kery-qi/yf/imagemagick/build/../MagickWand/magick-cli.c:1392:5
```

- Source link: `/home/kery-qi/yf/imagemagick/MagickCore/colorspace.c:2427`

## Reasoning

`TransformsRGBImage` allocates `logmap` in the `LogColorspace` branch at `MagickCore/colorspace.c:2427`. The PoC uses a `PseudoClass` GIF and `-set colorspace Log` so the image metadata enters the Log-to-sRGB path without first converting storage class. The subsequent resource limits make the cache operation fail during the PseudoClass-to-DirectClass transition, after `logmap` has been allocated. The function returns through an error path before the later `RelinquishMagickMemory(logmap)` call at `MagickCore/colorspace.c:2497`, so LSan reports the leaked allocation with the suspected function as the allocation frame.

The run uses the sanitizer-built `magick` executable itself, not a custom harness. The two repeated runs produced the same 262144-byte leak at the same source line, which validates this CSV-row memory leak case.

## Limitations

- The run also emits unrelated UBSan function-pointer-type diagnostics from `MagickCore/splay-tree.c` during option cloning. UBSan was set to non-halting for the child process so these unrelated diagnostics would not suppress LSan leak reporting.
- The PoC relies on resource limits to force the error return after allocation. Without that failure condition, the normal path releases `logmap`.
- The report confirms the LogColorspace PseudoClass error path and does not claim other colorspace branches are affected.

## Remediation

Release `logmap` before every error return after its allocation in the `LogColorspace` branch. In particular, free it before returning when `SyncImage(image, exception)` or `SetImageStorageClass(image, DirectClass, exception)` fails, or restructure this branch to use a single cleanup exit path.
