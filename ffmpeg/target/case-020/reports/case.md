# case-020 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed-integer-overflow report in `libavfilter/vf_w3fdif.c:298`, reproduced twice with the library harness.
- Reason: `config_input` accepts a valid 16-bit planar line size of 2147483632 bytes, then passes it to `FFALIGN(s->linesize[0], 32)`, whose `int` addition overflows before allocation.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build
- Binary SHA-256: build/ffmpeg ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6; build/libavfilter/libavfilter.a eebc45c1b5bb2e3895ec0d9c6a2248d095282ab625ccac7edaa0b0e9c105012d
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer, from build flags `-fsanitize=address,undefined`

## Validation Mode

- Mode: library-harness
- Mode reason: The suspected code is in `libavfilter`, a public FFmpeg library. The `ffmpeg` executable was tried with a lavfi input, but source/graph image-size validation rejected the oversized frame before `w3fdif` configuration. A library harness using the public filter graph API is the smallest valid way to configure the library path under test.
- Confirming target: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/build/w3fdif_config_harness linked against /home/kery-qi/yf/ffmpeg/build/libavfilter/libavfilter.a
- Auxiliary harness used: no; the self-written harness is the confirming library-harness evidence.

## Harness Details

- Harness used: yes
- Harness necessity: Needed because the FFmpeg CLI executable rejects the boundary dimensions in its source/graph input validation before `libavfilter/vf_w3fdif.c::config_input` is reached; direct library graph configuration reaches the vulnerable library function.
- Related library: libavfilter static library at /home/kery-qi/yf/ffmpeg/build/libavfilter/libavfilter.a
- Related library API/entrypoint: public `avfilter_graph_create_filter`, `avfilter_link`, and `avfilter_graph_config` APIs, configuring `buffer -> w3fdif -> buffersink`.
- Harness design rationale: The harness creates a `GRAY16LE` buffer source with `video_size=1073741816x4`, links it to `w3fdif`, and calls `avfilter_graph_config`. For 16-bit planar input, `av_image_fill_linesizes` returns `s->linesize[0] = 2147483632`, which is below `INT_MAX`; `FFALIGN(..., 32)` then evaluates `2147483632 + 31` in `int` arithmetic and UBSan reports signed overflow at the target line.
- Harness evidence role: Confirming evidence for this library target.

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/ffmpeg/build sanitized build directory, especially static FFmpeg libraries and `build/ffmpeg`

## Case

- ID: case-020
- File: libavfilter/vf_w3fdif.c
- Function: config_input
- Type: Integer Overflow
- Notes: CSV row JSON: `{"file":"libavfilter/vf_w3fdif.c","function":"config_input","id":"case-020","type":"Integer Overflow"}`

## PoC

- Files: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/pocs/w3fdif_config_harness.c; /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/pocs/run_harness.sh
- Harness binary: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/build/w3fdif_config_harness, SHA-256 18368f2b1fd0d167181e8bbd0a55f959c9f75e37ddb3f0f9444c8a81579cc873
- Command: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-020/build/w3fdif_config_harness`
- Working directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020
- Environment: captured in run JSON; key options include `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1` and `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`
- Timeout: 20 seconds

## Evidence

- Run log: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/runs/20260603T113310Z.stderr.txt
- Repeat run log: /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/runs/20260603T113328Z.stderr.txt
- Exit code: -6 for both confirming harness runs
- Sanitizer kind: UBSan
- Relevant excerpt: `runtime error: signed integer overflow: 2147483632 + 32 cannot be represented in type 'int'`
- Relevant stack/source frames: `config_input /home/kery-qi/yf/ffmpeg/build/src/libavfilter/vf_w3fdif.c:298:37`; `ff_filter_config_links /home/kery-qi/yf/ffmpeg/build/src/libavfilter/avfilter.c:422:28`; `avfilter_graph_config /home/kery-qi/yf/ffmpeg/build/src/libavfilter/avfiltergraph.c:1251:16`; `main /home/kery-qi/yf/ffmpeg/row-validation-output/case-020/pocs/w3fdif_config_harness.c:57:11`

## Reasoning

The sanitizer report directly names the suspected function and source line. In the source checkout, `libavfilter/vf_w3fdif.c:298` allocates `s->work_line[i]` with `av_calloc(FFALIGN(s->linesize[0], 32), sizeof(*s->work_line[0]))`. `FFALIGN` is defined as `(((x)+(a)-1)&~((a)-1))`, so the `int` addition overflows when `x` is `2147483632` and `a` is `32`. The harness reaches this path through libavfilter's graph configuration API and reproduces the same UBSan diagnostic twice.

An executable-level attempt was also captured: `/home/kery-qi/yf/ffmpeg/build/ffmpeg -hide_banner -nostdin -f lavfi -i nullsrc=s=1073741816x4:d=0.04 -vf format=gray16,w3fdif -frames:v 1 -f null -`. It failed during lavfi source opening with `Picture size 1073741816x4 is invalid`, without sanitizer evidence, so it is not used as confirmation.

## Limitations

The confirming PoC is a library harness, not a media-file or CLI PoC. This is appropriate for validating `libavfilter` library code, but the tested FFmpeg executable path rejects the same dimensions before reaching `w3fdif`. The harness validates the arithmetic defect during graph configuration; it does not attempt to allocate or process a real frame of that size.

## Remediation Hint

Promote the alignment arithmetic and allocation size calculation to a wider unsigned type, check that the aligned line size fits the allocator and downstream loop expectations, and reject dimensions that would overflow before calling `FFALIGN` or `av_calloc`.
