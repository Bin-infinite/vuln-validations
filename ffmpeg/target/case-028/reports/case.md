# case-028 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `adx_parse`
- Reason: The harness reaches the ADX parser fallback path with no ADX header and an oversized `AVCodecContext.ch_layout.nb_channels`. UBSan reports that `119304648 * 18` overflows `int` at `src/libavcodec/adx_parser.c:78`, inside the suspected function.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build
- Binary SHA-256: None; the provided sanitizer binary path is a build directory
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer, from build configuration `-fsanitize=address,undefined`
- Validated shared artifacts: `build/libavcodec/adx_parser.o` SHA-256 `884e198c958231c4dd47399548fb7a3eef24204953ce6a11b7a3a5700c066e68`; `build/libavcodec/parser.o` SHA-256 `7b418f43e81d4dfc253f5d0144a0277ca17a3c9a1830aa3f5d80ae300b95a5fe`; `build/libavcodec/libavcodec.a` SHA-256 `c860c4064a7a67b5502d5bdaa2259f34672d3854c8567e35a914b46b6563b941`; `build/libavutil/libavutil.a` SHA-256 `8f610480bb769247c74ce7765eca29d56c6f7051120b9e3ee11d7d160bae2418`

## Validation Mode

- Mode: library-harness
- Mode reason: `libavcodec/adx_parser.c` is a codec parser implementation in FFmpeg's `libavcodec` library. The suspected function is `static`, but it is exposed through the library parser descriptor `ff_adx_parser.parser_parse`, so a local harness can validate the library code without treating `ffmpeg` or `ffprobe` as the confirming target.
- Confirming target: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-028/build/adx_parser_overflow_harness`, linked with sanitized `build/libavcodec/adx_parser.o`, `build/libavcodec/parser.o`, and `build/libavutil/libavutil.a`
- Auxiliary harness used: no; the harness is the confirming target for this library case

## Harness Details

- Harness used: yes
- Harness necessity: The target code is a library parser, not executable-only code. The vulnerable `adx_parse` function is `static`, so the harness reaches it through the exported `ff_adx_parser` descriptor and the parser callback shape used by `libavcodec`.
- Related library: FFmpeg `libavcodec`, specifically `libavcodec/adx_parser.c`
- Related library API/entrypoint: `ff_adx_parser.parser_parse`, with `AVCodecParserContext` and `AVCodecContext` fields matching the ADX parser's normal callback contract
- Harness design rationale: The harness creates a zeroed parser context and codec context, assigns `AV_CODEC_ID_ADPCM_ADX`, leaves the input byte as non-header data so `s->header_size` remains zero, then sets `avctx->ch_layout.nb_channels` to `INT_MAX / 18 + 1`. That drives line 78, `s->block_size = avctx->ch_layout.nb_channels * BLOCK_SIZE`, with `BLOCK_SIZE == 18`.
- Harness evidence role: confirming evidence

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/artifacts
- Shared read-only artifacts: `/home/kery-qi/yf/ffmpeg/build` sanitized build directory

## Case

- ID: case-028
- File: libavcodec/adx_parser.c
- Function: adx_parse
- Type: Integer Overflow
- Notes: CSV row 28 only; no additional user-provided notes

## PoC

- Files: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-028/pocs/adx_parser_overflow_harness.c` SHA-256 `de13f9e88f872570bdd3b7afb4ebcf5d95ac302d50f0891a35964ddff81ab425`; `/home/kery-qi/yf/ffmpeg/row-validation-output/case-028/pocs/run_adx_parser_overflow.sh` SHA-256 `4b6464969576475de2709f4581f03ea13bf7ab8bcf992e62117d0318fbcdcfa5`; harness binary SHA-256 `1e5ec0ffcad55007b900171f604fb0d11d701851e4dae4cb9fb5d2e717204565`
- Build command: `clang -I. -Ibuild -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/pocs/adx_parser_overflow_harness.c -o /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/build/adx_parser_overflow_harness build/libavcodec/adx_parser.o build/libavcodec/parser.o build/libavutil/libavutil.a -pthread -lm -latomic -lz`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/ffmpeg/row-validation-output/case-028 --cwd /home/kery-qi/yf/ffmpeg/row-validation-output/case-028 --timeout 10 -- /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/pocs/run_adx_parser_overflow.sh`
- Working directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-028
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, plus helper defaults for MSan, TSan, and LSan captured in run JSON
- Timeout: 10 seconds

## Evidence

- Run log: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-028/runs/20260603T114552Z.stderr.txt`
- Exit code: 134
- Sanitizer kind: UBSan
- Relevant excerpt: `src/libavcodec/adx_parser.c:78:58: runtime error: signed integer overflow: 119304648 * 18 cannot be represented in type 'int'`
- Relevant stack/source frames: `#0 adx_parse /home/kery-qi/yf/ffmpeg/build/src/libavcodec/adx_parser.c:78:58`; `#1 main /home/kery-qi/yf/ffmpeg/row-validation-output/case-028/pocs/adx_parser_overflow_harness.c:45:16`
- Reproduction count: two captured run JSON files under `runs/`, both classified with UBSan detection

## Reasoning

The suspected integer overflow is validated. Source inspection shows that the ADX header-derived path bounds `channels` to one byte and `header_size` to a 16-bit field plus four, so that path does not provide a practical signed overflow at lines 59-60. The fallback path at lines 76-78 uses `avctx->ch_layout.nb_channels` directly and multiplies it by `BLOCK_SIZE` into the `int` field `s->block_size`. With `nb_channels = INT_MAX / 18 + 1`, UBSan reports the exact overflow at the suspected file and function. The stack confirms the sanitizer fired in `adx_parse`, not in unrelated setup or teardown.

## Limitations

This validation proves sanitizer-detectable undefined behavior through the parser library API. It does not demonstrate that a normal ADX file header alone can set such a large channel count, and it does not prove reachability through the `ffmpeg` or `ffprobe` executables. That limitation is acceptable for this case because the target is `libavcodec` parser library code and the selected validation mode is `library-harness`.

## Remediation Hint

Before assigning `s->block_size`, validate `avctx->ch_layout.nb_channels` against `INT_MAX / BLOCK_SIZE` and reject or clamp invalid channel counts. Prefer returning no frame or an error through the parser-facing caller rather than storing a wrapped block size.
