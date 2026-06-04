# case-012 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `deinterlace_slice`
- Reason: The sanitizer-built `ffmpeg` executable reaches `libavfilter/vf_estdif.c:356` with a tall `gray` frame and 2048 complex-filter threads. UBSan reports that `2000000 * 1074` cannot be represented in `int`.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Binary SHA-256: ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6
- Sanitizer family: ASan and UBSan build flags are present; the validating diagnostic is UBSan.

## Validation Mode

- Mode: executable-poc
- Mode reason: `vf_estdif.c` is compiled into the sanitizer-built FFmpeg executable, and the vulnerable filter can be driven through the normal `ffmpeg` command-line filter graph.
- Confirming target: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: No harness was needed because `ffmpeg -filter_complex ... estdif ...` reaches the target function.
- Related library: libavfilter, reached through the FFmpeg executable
- Related library API/entrypoint: command-line filter graph using the `estdif` video filter
- Harness design rationale: No self-written harness was used.
- Harness evidence role: Not used as evidence.

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012/artifacts
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/ffmpeg` and sanitizer build `/home/kery-qi/yf/ffmpeg/build`

## Case

- ID: case-012
- File: libavfilter/vf_estdif.c
- Function: deinterlace_slice
- Type: Integer Overflow
- Notes: CSV row 12 supplied only file, function, id, and type.

## PoC

- Files: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012/pocs/run_estdif_overflow.sh`
- PoC SHA-256: f1dcb988946819c26a455640cede13a67128dc0e99f7c251277a97ac6db5201c
- Command: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012/pocs/run_estdif_overflow.sh`
- Script command body: `/home/kery-qi/yf/ffmpeg/build/ffmpeg -hide_banner -v error -filter_complex_threads 2048 -f lavfi -i nullsrc=s=1x2000000:r=1,format=gray -filter_complex [0:v]estdif=mode=frame[out] -map [out] -frames:v 2 -f null -`
- Working directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-012
- Environment: captured by `validate_case.py run`; relevant settings include `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, and `LSAN_OPTIONS=detect_leaks=0`.
- Timeout: 30 seconds for the confirming runs.

## Evidence

- Confirming run 1: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012/runs/20260603T111841Z.run.json`
- Confirming run 1 log: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012/runs/20260603T111841Z.stderr.txt`
- Confirming run 1 exit code: -6
- Confirming run 2: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012/runs/20260603T111921Z.run.json`
- Confirming run 2 log: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012/runs/20260603T111921Z.stderr.txt`
- Confirming run 2 exit code: -6
- Sanitizer kind: UBSan
- Relevant excerpt: `src/libavfilter/vf_estdif.c:356:33: runtime error: signed integer overflow: 2000000 * 1074 cannot be represented in type 'int'`
- Relevant stack/source frames:
  - `deinterlace_slice` at `/home/kery-qi/yf/ffmpeg/build/src/libavfilter/vf_estdif.c:356:33`
  - `worker_func` at `/home/kery-qi/yf/ffmpeg/build/src/libavfilter/pthread.c:48:15`
  - `run_jobs` at `/home/kery-qi/yf/ffmpeg/build/src/libavutil/slicethread.c:65:9`
  - `thread_worker` at `/home/kery-qi/yf/ffmpeg/build/src/libavutil/slicethread.c:89:13`
- Source link: `/home/kery-qi/yf/ffmpeg/libavfilter/vf_estdif.c:356`, where `const int end = (height * (jobnr+1)) / nb_jobs;` multiplies two `int` values.

## Reasoning

The case is sanitizer-capturable because it is a signed integer overflow and the supplied build uses `-fsanitize=address,undefined`. The target code is part of the FFmpeg executable path, so the confirming evidence must come from running the sanitizer-built executable. The PoC uses a valid synthetic lavfi source with a one-pixel width and a two-million-line height, then asks the complex filter graph for 2048 filter threads. During ESTDIF slice processing, one worker enters `deinterlace_slice` with `height == 2000000` and `jobnr + 1 == 1074`, causing the `int` multiplication at line 356 to overflow before division by `nb_jobs`.

The diagnostic occurs at the suspected function and file in two independent captured runs of `/home/kery-qi/yf/ffmpeg/build/ffmpeg`, so this validates the CSV row hypothesis.

## Limitations

Earlier exploratory captured runs used smaller dimensions or an invalid too-large height and did not validate the case. The confirmed PoC relies on a high complex-filter thread count and a very tall synthetic frame, but it stays within FFmpeg's accepted image-size checks and does not require any custom harness.

## Remediation Hint

Compute slice boundaries with a wider type before division, for example by casting `height` or `jobnr + 1` to `int64_t` in the `start` and `end` expressions, then clamp or validate the result before using it as an `int` row index.
