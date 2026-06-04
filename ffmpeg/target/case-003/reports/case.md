# case-003 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `parse_playlist`
- Reason: A crafted existing HLS playlist parsed by the sanitizer-built `ffmpeg` executable with `-hls_flags append_list` triggers `y - 1900` in `libavformat/hlsenc.c:1266` with `y == INT_MIN`.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build
- Confirming executable: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Confirming executable SHA-256: ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6
- Binary SHA-256: Directory input; executable hash listed above
- Sanitizer family: ASan and UBSan, from the FFmpeg build configuration `-fsanitize=address,undefined`

## Validation Mode

- Mode: executable-poc
- Mode reason: `libavformat/hlsenc.c` is linked into the provided sanitizer-built `ffmpeg` executable, and `parse_playlist` is reached by the HLS muxer when `-hls_flags append_list` reads an existing playlist at the output path.
- Confirming target: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: No harness was needed because the vulnerable muxer path is reachable through the real `ffmpeg` command-line interface.
- Related library: libavformat, linked into /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Related library API/entrypoint: HLS muxer initialization through `avformat_write_header`, reached from the `ffmpeg` executable.
- Harness design rationale: No self-written harness was compiled or used; the PoC script only prepares local input files and runs the sanitizer-built executable.
- Harness evidence role: None; confirmation is based solely on captured runs of /home/kery-qi/yf/ffmpeg/build/ffmpeg.

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/artifacts
- Shared read-only artifacts: source checkout /home/kery-qi/yf/ffmpeg and sanitizer build /home/kery-qi/yf/ffmpeg/build

## Case

- ID: case-003
- File: libavformat/hlsenc.c
- Function: parse_playlist
- Type: Integer Overflow
- Notes: CSV row 3 supplied no extra notes.

## PoC

- Files: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/inputs/poc.m3u8 and /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/pocs/run_poc.sh
- Input SHA-256: 2f824db009aff935aa9b15f1afab1f7cbb4174d94a8f763ce575666faedaddfc
- Command: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-003/pocs/run_poc.sh`
- Scripted executable command: `/home/kery-qi/yf/ffmpeg/build/ffmpeg -hide_banner -nostdin -y -f lavfi -i anullsrc=r=8000:cl=mono -t 0.1 -c:a aac -hls_flags append_list -hls_time 1 out.m3u8`
- Working directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003
- Runtime working directory created by script: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/tmp/run-work
- Environment: validator-captured sanitizer defaults, including `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Timeout: 20 seconds

## Evidence

- Run logs: /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/runs/20260603T104834Z.stderr.txt and /home/kery-qi/yf/ffmpeg/row-validation-output/case-003/runs/20260603T104910Z.stderr.txt
- Run count: 2 captured runs
- Exit code: 134 in both captured runs
- Sanitizer kind: UBSan
- Relevant excerpt: `runtime error: signed integer overflow: -2147483648 - 1900 cannot be represented in type 'int'`
- Relevant stack/source frames: `parse_playlist` at /home/kery-qi/yf/ffmpeg/build/src/libavformat/hlsenc.c:1266:43, called by `hls_init` at /home/kery-qi/yf/ffmpeg/build/src/libavformat/hlsenc.c:3110:13, then `avformat_write_header`.
- Source link: /home/kery-qi/yf/ffmpeg/libavformat/hlsenc.c:1266 assigns `program_date_time.tm_year = y - 1900` after parsing `#EXT-X-PROGRAM-DATE-TIME`.

## Reasoning

The PoC creates an existing output playlist containing `#EXT-X-PROGRAM-DATE-TIME:-2147483648-01-01T00:00:00.000`. Running the real `ffmpeg` executable with `-hls_flags append_list` makes the HLS muxer call `parse_playlist(s, vs->m3u8_name, vs)` during initialization. The `%d` year parse accepts `-2147483648` as `INT_MIN`, and the subsequent subtraction `y - 1900` overflows a signed `int`. UBSan reports the overflow directly at the suspected function and source line in both captured runs, so this validates the reported integer overflow.

## Limitations

The validation used the local ASan+UBSan build only and did not test behavior in an optimized release build without sanitizers. The PoC validates the append-list playlist parsing path for a local file output and does not evaluate other HLS output protocols.

## Remediation Hint

Validate the parsed date components before arithmetic and reject out-of-range years before computing `tm_year`. Use a wider type or explicit boundary checks for `y - 1900`, and return `AVERROR_INVALIDDATA` for dates that cannot be represented by `struct tm`.
