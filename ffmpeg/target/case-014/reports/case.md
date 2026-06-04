# case-014 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow
- Reason: The sanitizer-built `ffmpeg` executable reproducibly aborts with UBSan when the `convolution` video filter is given a maximal signed 32-bit matrix coefficient. The stack reaches `libavfilter/vf_convolution.c:467` in `filter_3x3`, called directly from the suspected `filter_slice` worker at `libavfilter/vf_convolution.c:624`.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Provided sanitizer binary path: /home/kery-qi/yf/ffmpeg/build
- Binary SHA-256: ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer build; UBSan produced the confirming diagnostic.

## Validation Mode

- Mode: executable-poc
- Mode reason: `vf_convolution.c` is compiled into FFmpeg's video-filter pipeline and is reachable through the provided sanitizer-built `ffmpeg` executable with `-vf convolution`. The validation requirement therefore calls for running the executable itself.
- Confirming target: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not applicable; the executable exposes the vulnerable filter through normal CLI filtergraph input.
- Related library: Not applicable
- Related library API/entrypoint: Not applicable
- Harness design rationale: Not applicable
- Harness evidence role: Not applicable

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/ffmpeg source checkout and /home/kery-qi/yf/ffmpeg/build sanitizer build

## Case

- ID: case-014
- File: libavfilter/vf_convolution.c
- Function: filter_slice
- Type: Integer Overflow
- Notes: CSV row 14 supplied only file, function, id, and type.

## PoC

- Files: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/pocs/run_poc.sh; /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/inputs/filtergraph.txt
- PoC script SHA-256: f8ce504fd9b9e0ed89c971f9ae1366c10342651a34891137b9cb95779ed65d1e
- Filtergraph SHA-256: a208054fb9dadbf2df43614bcb0e8e305e4412cdccd0327644ca859c9e412cf1
- Command: `/home/kery-qi/yf/ffmpeg/build/ffmpeg -hide_banner -nostdin -f lavfi -i color=white:s=3x3:r=1:d=1 -vf "format=gray,convolution=0m='2147483647 0 0 0 0 0 0 0 0'" -frames:v 1 -f null -`
- Script command: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-014/pocs/run_poc.sh`
- Working directory: /home/kery-qi/yf/ffmpeg
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`; `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`; `LSAN_OPTIONS=detect_leaks=0`; `MSAN_OPTIONS=halt_on_error=1:symbolize=1`; `TSAN_OPTIONS=halt_on_error=1`
- Timeout: 20 seconds per run

## Evidence

- Run logs: /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/runs/20260603T111723Z.run.json; /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/runs/20260603T111817Z.run.json; /home/kery-qi/yf/ffmpeg/row-validation-output/case-014/runs/20260603T112028Z.run.json
- Exit code: -6 for each confirming run
- Run count: 3
- Sanitizer kind: UBSan
- Relevant excerpt: `runtime error: signed integer overflow: 255 * 2147483647 cannot be represented in type 'int'`
- Relevant stack/source frames:
  - `filter_3x3 /home/kery-qi/yf/ffmpeg/build/src/libavfilter/vf_convolution.c:467:25`
  - `filter_slice /home/kery-qi/yf/ffmpeg/build/src/libavfilter/vf_convolution.c:624:17`
  - `filter_frame /home/kery-qi/yf/ffmpeg/build/src/libavfilter/vf_convolution.c:847:5`
- Source link: /home/kery-qi/yf/ffmpeg/libavfilter/vf_convolution.c:467 multiplies 8-bit pixel values by user-supplied matrix entries into a signed `int`; /home/kery-qi/yf/ffmpeg/libavfilter/vf_convolution.c:624 invokes the selected filter from `filter_slice`.

## Reasoning

The `convolution` filter accepts matrix coefficients as signed integers from the filtergraph. The PoC supplies `2147483647` as the first 3x3 coefficient and uses a white generated video source converted to gray, producing a pixel value of 255. In `filter_3x3`, the expression `c0[x] * matrix[0]` overflows signed `int` before clipping or scaling can occur. UBSan reports that exact overflow and the stack shows the call came from `filter_slice`, which is the CSV row's suspected function. Because the evidence comes from the provided sanitizer-built `ffmpeg` executable and reproduces three times, this case is confirmed.

## Limitations

The PoC validates the 8-bit 3x3 `convolution` path. Other convolution modes and high-bit-depth paths contain similar integer accumulation patterns, but they were not separately minimized because the row only requires validation of `filter_slice` for this single case.

## Remediation Hint

Promote matrix multiplication and accumulation in the convolution filter paths to a wider type such as `int64_t`, then clamp or validate coefficients before converting back to the output pixel range.
