# case-027 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `filter_3x3`.
- Reason: Running the sanitizer-built FFmpeg executable with a crafted `convolution` filter matrix deterministically reaches `libavfilter/vf_convolution.c:467` and UBSan reports that `255 * 2147483647` cannot be represented in `int`.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build (provided sanitizer build directory); confirming executable: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Binary SHA-256: ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6
- Sanitizer family: ASan and UBSan enabled by build flags; UBSan observed in this case.

## Validation Mode

- Mode: executable-poc
- Mode reason: `vf_convolution.c` is libavfilter code, but the supplied sanitizer target is an FFmpeg build containing the `ffmpeg` executable, and the vulnerable filter is reachable through FFmpeg's normal `-vf convolution` input surface.
- Confirming target: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not used because the executable exposes the target code through the standard video filter graph.
- Related library: libavfilter, reached through the FFmpeg executable.
- Related library API/entrypoint: FFmpeg filter graph option `-vf convolution=...`, which reaches `filter_frame`, `filter_slice`, and then `filter_3x3`.
- Harness design rationale: No self-written harness was needed; the PoC uses a lavfi generated frame and FFmpeg's built-in filter pipeline.
- Harness evidence role: No harness evidence; confirmation is based only on executable runs.

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/ffmpeg source tree and /home/kery-qi/yf/ffmpeg/build sanitizer build.

## Case

- ID: case-027
- File: libavfilter/vf_convolution.c
- Function: filter_3x3
- Type: Integer Overflow
- Notes: 

## PoC

- Files: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/pocs/run-poc.sh
- Command: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-027/pocs/run-poc.sh`
- Working directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027
- Environment: ASAN_OPTIONS/UBSAN_OPTIONS/MSAN_OPTIONS/TSAN_OPTIONS/LSAN_OPTIONS captured in run JSON
- Timeout: 20 seconds

The script executes:

```sh
/home/kery-qi/yf/ffmpeg/build/ffmpeg \
  -nostdin -hide_banner -v error \
  -f lavfi -i "color=white:s=3x3:r=1:d=1" \
  -vf "format=gray,convolution=0m='2147483647 0 0 0 0 0 0 0 0'" \
  -frames:v 1 -f null -
```

## Evidence

- Run log: /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/runs/20260603T114239Z.stderr.txt and /home/kery-qi/yf/ffmpeg/row-validation-output/case-027/runs/20260603T114257Z.stderr.txt
- Exit code: -6 in both captured runs
- Sanitizer kind: UBSan
- Relevant excerpt: `src/libavfilter/vf_convolution.c:467:25: runtime error: signed integer overflow: 255 * 2147483647 cannot be represented in type 'int'`
- Relevant stack/source frames: `filter_3x3` at `vf_convolution.c:467`, called by `filter_slice` at `vf_convolution.c:624`, then `filter_frame` at `vf_convolution.c:847`, then FFmpeg filter graph code.

## Reasoning

The filter options allow a user-controlled 3x3 integer matrix. With an 8-bit white frame, the first sampled pixel value is 255. The PoC sets the first matrix coefficient to `2147483647`, so the first multiplication in the `int sum = ...` expression in `filter_3x3` overflows signed `int`. UBSan reports the overflow at the suspected function and source line in two independent executable runs. This validates the CSV row's integer-overflow hypothesis.

## Limitations

The validation covers the sanitizer-built FFmpeg executable at commit `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75` with `-fsanitize=address,undefined` and assembly disabled. It does not assess non-sanitized release behavior, downstream impact after clipping, or other convolution matrix sizes.

## Remediation Hint

Reject or clamp matrix coefficients so that pixel-coefficient products and the accumulated 3x3 sum cannot overflow, or widen the multiplication and accumulation to a checked 64-bit path before applying `rdiv`, `bias`, and clipping.
