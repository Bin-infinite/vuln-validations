# case-037 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan
- Reason: A library harness linked to the sanitizer-built `libgpac.so` calls the actual instrumented `av1_read_ns` helper with `n = 4294967295`. Two fresh validator-captured runs reproducibly abort in UBSan at `src/media_tools/av_parsers.c:1540` on `1 << w`, where `w` is 32.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary/build output supplied by orchestrator: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Confirming library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so
- Confirming library SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Related executable SHA-256: gpac 0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229; MP4Box c6a3a2f18c4fffb88753101cb0bf364a2596f7617a0ca8dc4eb23e0856de5a9f
- Sanitizer family: ASan and UBSan instrumentation is present in `libgpac.so`; the confirming diagnostic is UBSan.

## Validation Mode

- Mode: library-harness
- Mode reason: `av1_read_ns` is static code inside `libgpac.so`, and AV1 parsing is exposed as library functionality through `gf_av1_parse_obu`. The provided sanitizer path is a build output directory containing `libgpac.so` and executable frontends, so this case validates the library code directly.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so
- Auxiliary harness used: Yes. The harness uses exported `gf_bs_new`/`gf_bs_del`, locates the local `av1_read_ns` symbol in the unstripped sanitizer library, and calls that exact library function. No executable-contained finding is claimed.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-037
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-037/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-037/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-037/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-037/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-037/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-037/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac source checkout and /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc build output.

## Case

- ID: case-037
- File: src/media_tools/av_parsers.c
- Function: av1_read_ns
- Type: Integer Overflow
- Notes: CSV row number 37, JSON record `{"file":"src/media_tools/av_parsers.c","function":"av1_read_ns","id":"case-037","type":"Integer Overflow"}`.

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-037/pocs/av1_read_ns_harness.c; /home/kery-qi/yf/gpac/row-validation-output/case-037/pocs/run_av1_read_ns.sh; /home/kery-qi/yf/gpac/row-validation-output/case-037/inputs/n-boundary.txt
- PoC hashes: harness source 1eb0ecb5253f00bed2de1e818c52468e6f1789842119706f61683a9937937068; run script 64573684eb2dd68275e287064bbc20e3cad926459b0978707fd7e47989237161; input value file e65633bae2c4b3af83a315c42cf4acd12e7510275a1b6370fcbf9f51de1b2045
- Built harness: /home/kery-qi/yf/gpac/row-validation-output/case-037/build/av1_read_ns_harness, SHA-256 e130dd619558aec30d54cf409f514e090da811b864b66a97735e7b384d74013a
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-037 --cwd /home/kery-qi/yf/gpac/row-validation-output/case-037 --timeout 20 -- /home/kery-qi/yf/gpac/row-validation-output/case-037/pocs/run_av1_read_ns.sh 4294967295`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-037
- Environment: captured by the validator runner; key options were `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1` and `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`.
- Timeout: 20 seconds

## Evidence

- Fresh confirming run 1: /home/kery-qi/yf/gpac/row-validation-output/case-037/runs/20260603T082927Z.run.json
- Fresh confirming run 1 stderr: /home/kery-qi/yf/gpac/row-validation-output/case-037/runs/20260603T082927Z.stderr.txt
- Fresh confirming run 1 exit code: -6
- Fresh confirming run 2: /home/kery-qi/yf/gpac/row-validation-output/case-037/runs/20260603T082948Z.run.json
- Fresh confirming run 2 stderr: /home/kery-qi/yf/gpac/row-validation-output/case-037/runs/20260603T082948Z.stderr.txt
- Fresh confirming run 2 exit code: -6
- Sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/gpac/src/media_tools/av_parsers.c:1540:13: runtime error: shift exponent 32 is too large for 32-bit type 'int'`
- Relevant stack/source frames: `av1_read_ns` at /home/kery-qi/yf/gpac/src/media_tools/av_parsers.c:1540, then harness `main` at /home/kery-qi/yf/gpac/row-validation-output/case-037/pocs/av1_read_ns_harness.c:75.
- Source link: /home/kery-qi/yf/gpac/src/media_tools/av_parsers.c:1535 defines `av1_read_ns`; line 1540 computes `u32 m = (1 << w) - n`; line 1541 asserts `w < 32` only after the undefined shift.

## Reasoning

For `n = 4294967295`, `av1_read_ns` computes `w = floor(log2(n)) + 1`, which is 32. The next statement shifts the 32-bit `int` constant `1` by 32 before the guard assertion executes, producing undefined behavior. The sanitizer report points directly to the suspected function and exact source line in the sanitizer-built GPAC library, and the same diagnostic reproduced in two fresh captured runs.

The normal AV1 parser callers inspected in this file pass smaller values: tile width/height call sites derive `n` from tile superblock limits, and the global-motion subexponential path derives bounded `mx` values from AV1 motion parameter constants. This PoC validates the helper's unchecked boundary condition at the library function level; it does not demonstrate a complete end-user AV1 file or a GPAC executable command line that reaches `n = UINT32_MAX`.

## Limitations

- `av1_read_ns` is a static local symbol, so the harness resolves its offset from the unstripped sanitizer `libgpac.so` rather than calling an exported API.
- The confirming evidence is a library harness run, not a `gpac` or `MP4Box` executable run.
- I did not prove reachability of `n = 4294967295` from a standards-conformant or malformed AV1 input through `gf_av1_parse_obu`.
- Earlier run logs in this same output directory include failed harness-compilation attempts and older successful runs; the two fresh runs listed above are the evidence used for this verdict.

## Remediation Hint

Compute the mask using a 64-bit unsigned value or reject `n` values that produce `w >= 32` before shifting. Move the bound check before `1 << w`, and consider handling `n == 0` explicitly because `log(0)` is not a valid integer-width calculation.
