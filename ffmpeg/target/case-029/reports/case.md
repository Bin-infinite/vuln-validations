# case-029 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `g723_1_parse`
- Reason: Two captured runs triggered the same UBSan diagnostic at `src/libavcodec/g723_1_parser.c:40:39`, the multiplication of `frame_size[buf[0] & 3]` by `avctx->ch_layout.nb_channels`.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build
- Binary SHA-256: None; the provided sanitizer binary path is a build directory. Related hashes: `build/ffmpeg` ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6, `build/libavcodec/libavcodec.a` c860c4064a7a67b5502d5bdaa2259f34672d3854c8567e35a914b46b6563b941, `build/libavcodec/g723_1_parser.o` 7ac09b74c4ae76b5dc656368681b10063f111e92a3fdca7bb1cc0f5689512f19
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer build; UBSan produced the confirming diagnostic.

## Validation Mode

- Mode: library-harness
- Mode reason: `libavcodec/g723_1_parser.c` is a libavcodec parser component exposed through the `AVCodecParser` descriptor `ff_g723_1_parser`; the provided target is an instrumented FFmpeg build directory containing static libraries and executables, not a single executable-only validation target.
- Confirming target: `/home/kery-qi/yf/ffmpeg/build/libavcodec/g723_1_parser.o` linked into the case harness and invoked through `ff_g723_1_parser.parser_parse`.
- Auxiliary harness used: no; the self-written harness is the confirming library harness.

## Harness Details

- Harness used: yes
- Harness necessity: `g723_1_parse` is a static parser callback, so the smallest stable way to reach it is through the exported `ff_g723_1_parser` library descriptor. There is no case-specific executable input format requirement in the row, and the validated code is part of libavcodec parser library behavior.
- Related library: FFmpeg libavcodec, `/home/kery-qi/yf/ffmpeg/build/libavcodec/g723_1_parser.o` from the sanitized build
- Related library API/entrypoint: `ff_g723_1_parser.parser_parse(AVCodecParserContext *, AVCodecContext *, const uint8_t **, int *, const uint8_t *, int)`
- Harness design rationale: The harness creates minimal `AVCodecParserContext`, `AVCodecContext`, and parser private data, reads a one-byte G.723.1 input, sets `nb_channels` to `INT_MAX / 24 + 64`, and calls the parser callback. It stubs `ff_combine_frame` and `ff_parse_close` only to satisfy unresolved symbols because the integer overflow occurs before `ff_combine_frame` is called.
- Harness evidence role: confirming evidence

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/artifacts
- Shared read-only artifacts: `/home/kery-qi/yf/ffmpeg` source tree and `/home/kery-qi/yf/ffmpeg/build` sanitized build; case-specific files are under `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029`.

## Case

- ID: case-029
- File: libavcodec/g723_1_parser.c
- Function: g723_1_parse
- Type: Integer Overflow
- Notes: CSV row JSON only supplied file, function, id, and type.

## PoC

- Files: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029/pocs/g723_parser_overflow_harness.c` (SHA-256 a2dda4ad6b9dd2bec0f8504f80d1ce674b9bde2b7acdb9fd4abd5db518efeb09), `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029/pocs/run_g723_parser_overflow.sh`, `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029/inputs/g723_mode0.bin` (SHA-256 6e340b9cffb37a989ca544e6bb780a2c78901d3fb33738768511a30617afa01d), `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029/build/g723_parser_overflow_harness` (SHA-256 f2b9288e4edc016dc4336891f6985bc95b2e58f71f6317c1e5e3b3a1f0c3d68c)
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/ffmpeg/row-validation-output/case-029 --cwd /home/kery-qi/yf/ffmpeg/row-validation-output/case-029 --timeout 20 -- bash /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/pocs/run_g723_parser_overflow.sh`
- Working directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-029
- Environment: Captured by run JSON; relevant options include `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1` and `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`.
- Timeout: 20 seconds

## Evidence

- Run log: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029/runs/20260603T114752Z.stderr.txt` and `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029/runs/20260603T114823Z.stderr.txt`
- Exit code: 134 for both captured runs
- Sanitizer kind: UBSan
- Relevant excerpt: `src/libavcodec/g723_1_parser.c:40:39: runtime error: signed integer overflow: 24 * 89478549 cannot be represented in type 'int'`
- Relevant stack/source frames: `#0 g723_1_parse /home/kery-qi/yf/ffmpeg/build/src/libavcodec/g723_1_parser.c:40:39`; `#1 main /home/kery-qi/yf/ffmpeg/row-validation-output/case-029/pocs/g723_parser_overflow_harness.c:70:12`

## Reasoning

The suspected source computes `next = frame_size[buf[0] & 3] * FFMAX(1, avctx->ch_layout.nb_channels)`. The one-byte input `0x00` selects `frame_size[0] == 24`. The harness sets `avctx->ch_layout.nb_channels` to 89,478,549, making the signed `int` product exceed `INT_MAX`. UBSan reports exactly this signed integer overflow at `g723_1_parse`, before any stubbed frame-combining behavior can influence the result. The same diagnostic was captured twice, so this validates the CSV row's integer overflow hypothesis.

## Limitations

The confirmation uses a library harness rather than an end-to-end media file through `ffmpeg` or `ffprobe`, because the row targets a libavcodec parser callback and did not provide a container-level executable input path. The harness deliberately uses an extreme channel count that may not be reachable from all normal demuxer paths, so this confirms the sanitizer-detectable arithmetic flaw in the parser API path rather than proving practical exploitability from every frontend.

## Remediation Hint

Validate or cap `avctx->ch_layout.nb_channels` before multiplying by `frame_size[...]`, and compute the product with checked arithmetic or a wider type before converting back to `int`.
