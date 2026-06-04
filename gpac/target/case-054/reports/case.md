# case-054 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan float-cast-overflow diagnostic from the sanitizer-built `gpac` executable.
- Reason: A crafted local MPEG video stream plus an extreme playback start value reaches `mpgviddmx_process` and triggers UBSan at `src/filters/reframe_mpgvid.c:1037`.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Provided binary path: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Confirming executable: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Confirming executable SHA-256: 0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229
- Instrumented library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Instrumented library SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Sanitizer family: ASan and UBSan symbols are present; confirming evidence is UBSan.

## Validation Mode

- Mode: executable-poc
- Mode reason: `reframe_mpgvid.c` registers the built-in `rfmpgvid` filter, and the provided sanitizer build contains a `gpac` executable that loads the instrumented `libgpac`. The confirming evidence therefore must come from running that executable.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Auxiliary harness used: no

## Harness Details

- Harness used: no self-written harness.
- Harness necessity: not applicable; the executable exposes the target filter through the GPAC filter graph.
- Related library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library API/entrypoint: built-in `rfmpgvid` filter, invoked by the `gpac` filter graph.
- Harness design rationale: not applicable.
- Harness evidence role: none.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-054
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-054/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-054/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-054/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-054/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-054/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-054/artifacts
- Shared read-only artifacts: repository checkout and sanitizer install tree under `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`.

## Case

- ID: case-054
- File: src/filters/reframe_mpgvid.c
- Function: mpgviddmx_process
- Type: Integer Overflow
- Notes: The sanitizer class reported by UBSan is a floating-point-to-unsigned-integer conversion overflow in the suspected function. This is still an integer-domain overflow at the final cast to `u64`.

## PoC

- Generator: /home/kery-qi/yf/gpac/row-validation-output/case-054/pocs/gen_tiny_m2v.py
- Run script: /home/kery-qi/yf/gpac/row-validation-output/case-054/pocs/run_gpac_poc.sh
- Inputs:
  - /home/kery-qi/yf/gpac/row-validation-output/case-054/inputs/frame.m2v, SHA-256 c1b68dd0da56b5bd4e26d4aa83cf471032828d9cd9bd2e5783bf75ecfb633eb4
  - /home/kery-qi/yf/gpac/row-validation-output/case-054/inputs/tiny.m2v, SHA-256 b84728e4ee813b71d2a785bfc9e1fe449c364d274c5b8e13d5d707973463e190
- Confirming command: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac -i /home/kery-qi/yf/gpac/row-validation-output/case-054/inputs/frame.m2v:ext=m2v rfmpgvid -o null:start=1e308`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-054
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, plus MSAN/TSAN/LSAN defaults captured in each run JSON.
- Timeout: 10 seconds

## Evidence

- Run count: 5 total captured runs; 2 confirming runs reproduced the same UBSan diagnostic.
- Confirming run logs:
  - /home/kery-qi/yf/gpac/row-validation-output/case-054/runs/20260603T102718Z.run.json
  - /home/kery-qi/yf/gpac/row-validation-output/case-054/runs/20260603T102806Z.run.json
- Exit code: -6 for both confirming runs.
- Sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/gpac/src/filters/reframe_mpgvid.c:1037:28: runtime error: inf is outside the range of representable values of type 'unsigned long'`
- Relevant stack/source frames:
  - `mpgviddmx_process /home/kery-qi/yf/gpac/src/filters/reframe_mpgvid.c:1037:28`
  - `gf_filter_process_task /home/kery-qi/yf/gpac/src/filter_core/filter.c:3253:7`
  - `gf_fs_run /home/kery-qi/yf/gpac/src/filter_core/filter_session.c:2726:3`
  - `gpac_main /home/kery-qi/yf/gpac/applications/gpac/gpac.c:1585:7`
- Path confirmation: the graph run connected `fin -> rfmpgvid -> fout:null`, confirming the executable exercised the suspected filter.

## Reasoning

The crafted `frame.m2v` input is a small local MPEG video elementary stream that causes the `rfmpgvid` filter to parse video frames. Passing `-o null:start=1e308` sends an extreme playback start range through the executable filter graph. In `mpgviddmx_process`, the seek branch computes `ctx->start_range * ctx->cur_fps.num` and casts the result to `u64` at line 1037. UBSan reports that the computed value is infinity and cannot be represented as `unsigned long`, aborting in the suspected function. The same executable command reproduced the sanitizer diagnostic twice, so the case is confirmed.

## Limitations

The provided sanitizer binary path is a directory, so the confirming run used the `gpac` executable inside that sanitizer install tree. Header-only and normal frame-only runs did not trigger a sanitizer diagnostic; the confirmed condition requires an extreme playback start value that reaches the seek calculation. The diagnostic is UBSan float-cast-overflow rather than signed integer overflow, but it validates an overflow into the `u64` target type in the suspected function.

## Remediation Hint

Validate `ctx->start_range` before multiplying by `ctx->cur_fps.num` and before casting to `u64`. Reject non-finite or out-of-range seek values, or clamp the computed frame count only after an explicit finite range check.
