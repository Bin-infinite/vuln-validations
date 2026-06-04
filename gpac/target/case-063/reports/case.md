# case-063 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan division by zero in `restamp_configure_pid`
- Reason: The sanitizer-built GPAC executable reproducibly reports `src/filters/restamp.c:206:10: runtime error: division by zero` when a visual H.263 PID with FPS metadata is passed through `restamp:fps=-1/0`.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Provided binary path: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Confirming executable: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Confirming executable SHA-256: 0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229
- Linked libgpac SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Sanitizer family: UBSan

## Validation Mode

- Mode: executable-poc
- Mode reason: `restamp` is a GPAC filter compiled into libgpac and loaded by the provided sanitizer-built `gpac` executable. The case was therefore validated by running that executable with a crafted local filter graph.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: Not used. The executable accepts a filter graph that reaches the suspected filter through GPAC's normal PID negotiation path.
- Related library: Not applicable; no self-written harness was used as evidence.
- Related library API/entrypoint: Not applicable.
- Harness design rationale: Not applicable.
- Harness evidence role: Not applicable.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-063
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-063/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-063/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-063/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-063/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-063/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-063/artifacts
- Shared read-only artifacts: repository source tree and sanitizer build under /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc

## Case

- ID: case-063
- File: src/filters/restamp.c
- Function: restamp_configure_pid
- Type: Divide By Zero
- Notes: The triggering condition is a negative `restamp` FPS whose denominator is zero. In the negative-FPS branch, the input PID FPS denominator is divided by `ctx->fps.den`.

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-063/inputs/minimal.h263, /home/kery-qi/yf/gpac/row-validation-output/case-063/pocs/run_restamp_divzero.sh
- Input SHA-256: 01d7abb0b121cac6ca58a8e27126ad2bed2d9a6b0f7e535b0a2cd60d543007f3
- Run script SHA-256: af07405a3edf3c725f7a9e938a14b12f4d8caea216655698d652141b8570e512
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-063 --cwd /home/kery-qi/yf/gpac/row-validation-output/case-063 --timeout 10 -- /home/kery-qi/yf/gpac/row-validation-output/case-063/pocs/run_restamp_divzero.sh`
- Script command: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac -i /home/kery-qi/yf/gpac/row-validation-output/case-063/inputs/minimal.h263 rfh263:fps=30/1 restamp:fps=-1/0 inspect:log=null`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-063
- Environment: Validator defaults captured in run JSON, including `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Timeout: 10 seconds

## Evidence

- Confirming run logs: /home/kery-qi/yf/gpac/row-validation-output/case-063/runs/20260603T105338Z.stderr.txt and /home/kery-qi/yf/gpac/row-validation-output/case-063/runs/20260603T105446Z.stderr.txt
- Exit code: -6 for both confirming runs
- Run count: 5 captured total; 2 confirming H.263 runs with the final PoC, 3 earlier exploratory raw-video runs rejected as unrelated because they stopped in `filter_props.c` before reaching `restamp`.
- Sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/gpac/src/filters/restamp.c:206:10: runtime error: division by zero`
- Relevant stack/source frames:
  - `restamp_configure_pid` at /home/kery-qi/yf/gpac/src/filters/restamp.c:206
  - `gf_filter_pid_configure` at /home/kery-qi/yf/gpac/src/filter_core/filter_pid.c:977
  - `gf_filter_pid_connect_task` at /home/kery-qi/yf/gpac/src/filter_core/filter_pid.c:1417
  - `gpac_main` at /home/kery-qi/yf/gpac/applications/gpac/gpac.c:1585

## Reasoning

The PoC creates a visual H.263 PID with `GF_PROP_PID_FPS=30/1` via `rfh263:fps=30/1`, then connects it to `restamp:fps=-1/0`. During PID configuration, `restamp_configure_pid` reads the input FPS property and enters the negative-FPS branch because `ctx->fps.num` is negative. The code copies the input FPS into `f`, multiplies `f.num`, and then executes `f.den /= ctx->fps.den` at line 206. Since the configured denominator is zero, UBSan reports division by zero at the suspected source line. The same executable PoC reproduced the diagnostic twice.

## Limitations

The provided binary path is a sanitizer build directory rather than a single executable, so the confirming executable used for runtime validation was `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac`. Earlier attempts using `rfrawvid` were discarded because this sanitizer build aborts on an unrelated pixel-format function-pointer diagnostic before reaching the suspected filter. The final H.263 PoC avoids that unrelated path and reaches the target function directly through normal GPAC filter graph execution.

## Remediation Hint

Reject or normalize zero denominators for `restamp`'s `fps` option before PID configuration, and guard the negative-FPS branch in `restamp_configure_pid` so `ctx->fps.den` is nonzero before dividing.
