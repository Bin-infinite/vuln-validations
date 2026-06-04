# case-014 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported a null pointer passed to `strnicmp` from `amrdmx_process` in `src/filters/reframe_amr.c`.
- Reason: The sanitizer-built `gpac` executable reaches the target function through a documented `fin:pck` packet-injection filter graph. A packet with size 1 and a NULL data pointer makes `amrdmx_process` assign `start = data` and call `strnicmp(start, "#!AMR\n", 6)` while `start` is NULL.

## Target

- Repository: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Worktree dirty at init: `True`
- Supplied sanitizer path: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- Supplied path note: this path is a sanitizer build output directory, not a single executable.
- Confirming executable: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac`
- Confirming executable SHA-256: `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- Linked library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Linked library SHA-256: `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Sanitizer family: UBSan for the confirming null-pointer diagnostic; ASan/UBSan runtime options were enabled by the helper.

## Validation Mode

- Mode: executable-poc
- Mode reason: `amrdmx_process` is part of GPAC's built-in AMR reframer in sanitizer-built `libgpac`, and the validation target supplied for this case is the sanitizer build output containing the `gpac` executable. Confirmation was therefore obtained by running that executable with a crafted local filter graph.
- Confirming target: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac`
- Auxiliary harness used: none

## Workspace

- Output directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014`
- Workspace directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014/workspace`
- Build directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014/build`
- PoC directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014/pocs`
- Input directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014/inputs`
- Run directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014/runs`
- Artifact directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014/artifacts`
- Shared read-only artifacts: repository source tree and sanitizer build directory under `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`.

## Case

- ID: `case-014`
- File: `src/filters/reframe_amr.c`
- Function: `amrdmx_process`
- Type: Null Pointer Dereference
- Notes: CSV row 14, no extra description supplied.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-014/pocs/run_repro.sh` and `/home/kery-qi/yf/gpac/row-validation-output/case-014/pocs/make_inputs.py`
- Confirming command: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac -no-probe 'fin:src=null:pck=1@(nil):#Extension=amr:#StreamType=225' rfamr inspect:full:log=null -stats`
- Equivalent script command: `/home/kery-qi/yf/gpac/row-validation-output/case-014/pocs/run_repro.sh null-packet`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-014`
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `MSAN_OPTIONS=halt_on_error=1:symbolize=1`, `TSAN_OPTIONS=halt_on_error=1`, `LSAN_OPTIONS=detect_leaks=0`
- Timeout: 10 seconds
- Input generation: `make_inputs.py` generated small normal AMR/AMR-WB files used as negative controls. The confirming PoC uses GPAC's `fin:pck` data syntax (`size@address`) rather than an external input file.

## Evidence

- Confirming run log 1: `/home/kery-qi/yf/gpac/row-validation-output/case-014/runs/20260603T033059Z.stderr.txt`
- Confirming run JSON 1: `/home/kery-qi/yf/gpac/row-validation-output/case-014/runs/20260603T033059Z.run.json`
- Confirming run 1 exit code: `-6`
- Confirming run log 2: `/home/kery-qi/yf/gpac/row-validation-output/case-014/runs/20260603T033148Z.stderr.txt`
- Confirming run JSON 2: `/home/kery-qi/yf/gpac/row-validation-output/case-014/runs/20260603T033148Z.run.json`
- Confirming run 2 exit code: `-6`
- Sanitizer kind: UBSan
- Relevant excerpt: `src/filters/reframe_amr.c:424:17: runtime error: null pointer passed as argument 1, which is declared to never be null`
- Relevant stack/source frames: `#0 amrdmx_process /home/kery-qi/yf/gpac/src/filters/reframe_amr.c:424:8`; `#1 gf_filter_process_task /home/kery-qi/yf/gpac/src/filter_core/filter.c:3253:7`; `#4 gpac_main /home/kery-qi/yf/gpac/applications/gpac/gpac.c:1585:7`
- Source link: `/home/kery-qi/yf/gpac/src/filters/reframe_amr.c:378` obtains packet data; `/home/kery-qi/yf/gpac/src/filters/reframe_amr.c:381` assigns `start = data`; `/home/kery-qi/yf/gpac/src/filters/reframe_amr.c:424` passes `start` to `strnicmp`.
- Negative controls: regular AMR-family file runs under `/home/kery-qi/yf/gpac/row-validation-output/case-014/runs/20260603T032821Z.run.json` and `/home/kery-qi/yf/gpac/row-validation-output/case-014/runs/20260603T032822Z.run.json` exited 0 with no sanitizer finding.
- Auxiliary attempts: runs using `pck=1@(nil)` without `src=null` and invalid non-null pointer values were exploratory only; the confirmation above relies on the two runs that reached `amrdmx_process`.

## Reasoning

`amrdmx_process` assumes that any packet returned by `gf_filter_pid_get_packet(ctx->ipid)` has a non-NULL data pointer. The code stores the result of `gf_filter_pck_get_data` in `data`, copies it to `start`, and then, while `ctx->skip_magic` is true, calls `strnicmp(start, "#!AMR\n", 6)` without checking `data`, `start`, or `pck_size`.

The executable PoC constructs a local GPAC filter graph with `fin:pck=1@(nil)` and AMR file PID properties. That documented `fin:pck` input surface creates a packet with a declared payload size and a NULL payload address; `rfamr` accepts the PID and processes the packet. UBSan then reports the null argument at `reframe_amr.c:424`, inside the suspected function. The same command reproduced twice with the same source location and abort behavior, so the case is confirmed.

## Limitations

- The confirming input is a GPAC filter-graph packet injection, not a conventional `.amr` file on disk.
- Normal tiny AMR and AMR-WB files did not trigger the issue in the captured negative-control runs because `fin` emitted memory-backed packets.
- The initialized manifest records the supplied sanitizer path as a directory; the actual executable used for confirmation is listed above.

## Remediation Hint

Before using packet data in `amrdmx_process`, validate that `gf_filter_pck_get_data` returned a non-NULL pointer and that `pck_size` is large enough for the planned magic-header checks and TOC reads. Return an error or drop malformed packets before calling `strnicmp` or reading `start[0]`.
