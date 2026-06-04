# case-009 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported an out-of-range conversion to `int` in `libavfilter/vf_v360.c:4780`, inside `config_output`.
- Reason: The sanitizer-built `ffmpeg` executable reaches `v360` through a normal filter graph and aborts reproducibly while computing output height from accepted `w`, `h_fov`, and `v_fov` options.

## Target

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/ffmpeg/build (confirming executable: /home/kery-qi/yf/ffmpeg/build/ffmpeg)
- Binary SHA-256: ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6
- Sanitizer family: ASan and UBSan build flags observed in `build/ffmpeg -buildconf`; confirming evidence is UBSan.

## Validation Mode

- Mode: executable-poc
- Mode reason: `config_output` is a filter configuration callback compiled into the provided `ffmpeg` executable and exposed through the `v360` video filter, so confirmation must come from running the sanitizer-built executable.
- Confirming target: /home/kery-qi/yf/ffmpeg/build/ffmpeg
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: No harness was needed because `ffmpeg -vf v360=...` reaches the target callback through the public executable interface.
- Related library: libavfilter, filter `v360`
- Related library API/entrypoint: FFmpeg filter graph configuration calls `config_output` for `v360`.
- Harness design rationale: Not used.
- Harness evidence role: Not used; all confirming evidence comes from executable runs.

## Workspace

- Output directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009
- Workspace directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/workspace
- Build directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/build
- PoC directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/pocs
- Input directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/inputs
- Run directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/runs
- Artifact directory: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/artifacts
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/ffmpeg` and sanitizer executable `/home/kery-qi/yf/ffmpeg/build/ffmpeg`

## Case

- ID: case-009
- File: libavfilter/vf_v360.c
- Function: config_output
- Type: Integer Overflow
- Notes: CSV row 9 supplied only file, function, id, and type.

## PoC

- Files: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/pocs/run_v360_fov_overflow.sh (SHA-256 148c45ee4cd188692f24d56277cc7c4550145c3b2cc3f02c065c10618908dc92)
- Command: `./build/ffmpeg -hide_banner -v verbose -f lavfi -i nullsrc=s=16x8:d=0.1 -vf v360=input=equirect:output=flat:interp=line:w=32767:h_fov=0.000001:v_fov=180 -frames:v 1 -f null -`
- Working directory: /home/kery-qi/yf/ffmpeg
- Environment: captured by `validate_case.py`; key values include `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, and `LSAN_OPTIONS=detect_leaks=0`.
- Timeout: 10 seconds for the confirming runs.

## Evidence

- Run log: /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/runs/20260603T111014Z.stderr.txt and /home/kery-qi/yf/ffmpeg/row-validation-output/case-009/runs/20260603T111044Z.stderr.txt
- Exit code: -6 for both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `src/libavfilter/vf_v360.c:4780:13: runtime error: -8.59003e+19 is outside the range of representable values of type 'int'`
- Relevant stack/source frames: `config_output` at `/home/kery-qi/yf/ffmpeg/build/src/libavfilter/vf_v360.c:4780:13`; called by `ff_filter_config_links`, `graph_config_links`, `avfilter_graph_config`, and `configure_filtergraph`.

## Reasoning

The executable PoC uses a small lavfi source and accepted `v360` options. In `config_output`, the `output=flat` branch allows only `w` to be specified when both horizontal and vertical FoV are also present. The height expression at `libavfilter/vf_v360.c:4780` is:

```c
h = w / tanf(s->h_fov * M_PI / 360.f) * tanf(s->v_fov * M_PI / 360.f);
```

With `w=32767`, `h_fov=0.000001`, and `v_fov=180`, this expression produces a value outside the representable range of `int`. UBSan reports the undefined conversion at the target source line before graph configuration completes. The same command was captured twice with the same sanitizer class, exit code, and target frame, so the case is confirmed.

An exploratory run using `interp=near` also reached `config_output`, but it triggered a separate UBSan diagnostic in `v360_slice` for pointer arithmetic on a null `ker` base. That run is not used as confirming evidence for this integer-overflow case.

## Limitations

The sanitizer evidence is for an out-of-range floating-point result converted into `int`, which is the concrete integer-range failure reachable in `config_output` for this row. The run validates the executable path through `ffmpeg`; it does not attempt to enumerate all `v360` projection and FoV combinations. No custom harness was used.

## Remediation Hint

Validate derived dimensions before assigning them to `int`: compute the FoV-derived width or height in a wider floating type, reject non-finite or out-of-range values, and run the usual image-size checks before storing the result in `s->width`, `s->height`, or `outlink` dimensions.
