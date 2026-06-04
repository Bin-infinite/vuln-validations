# case-043 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-buffer-overflow in `amrdmx_process`
- Reason: A sanitizer-built `gpac` executable run with a short AMR file packet reaches `src/filters/reframe_amr.c:457`, reading past the injected packet buffer after `remain` is decremented by the AMR magic offset without first checking the packet length.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: directory input; confirming executable `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac` SHA-256 `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- Sanitizer family: AddressSanitizer

## Validation Mode

- Mode: executable-poc
- Mode reason: `rfamr` is compiled into the supplied sanitizer build and is reachable from the GPAC command-line filter engine. Confirmation therefore uses the sanitizer-built `gpac` executable rather than a self-written harness.
- Confirming target: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac`
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: no harness was needed because the executable filter graph can inject a file packet and route it through `rfamr`
- Related library: not applicable; executable-level validation
- Related library API/entrypoint: not applicable; executable-level validation
- Harness design rationale: not applicable; no harness was written
- Harness evidence role: not applicable; confirmation is based only on sanitizer-built executable runs

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-043
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-043/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-043/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-043/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-043/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-043/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-043/artifacts
- Shared read-only artifacts: repository checkout `/home/kery-qi/yf/gpac`; sanitizer build directory `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`

## Case

- ID: case-043
- File: src/filters/reframe_amr.c
- Function: amrdmx_process
- Type: Integer Overflow
- Notes: CSV row provided only file, function, id, and type.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-043/pocs/run_short_header.sh`; reference payload `/home/kery-qi/yf/gpac/row-validation-output/case-043/inputs/short_header.amr` SHA-256 `718409427b57a7b54f0bb6359715bc4981dd786255649280830eca5b2eb7b783`
- Command: `/home/kery-qi/yf/gpac/row-validation-output/case-043/pocs/run_short_header.sh`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-043`
- Environment: helper-captured sanitizer defaults, including `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`
- Timeout: 10 seconds

The script runs:

```sh
/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac "fin:src=null:pck=str@#!AM:#StreamType=0xE1:#Extension=amr" rfamr inspect:mode=pck
```

## Evidence

- Run log: `/home/kery-qi/yf/gpac/row-validation-output/case-043/runs/20260603T095742Z.stderr.txt`
- Exit code: -6
- Sanitizer kind: AddressSanitizer
- Relevant excerpt: `ERROR: AddressSanitizer: heap-buffer-overflow`; `READ of size 1`; `SUMMARY: AddressSanitizer: heap-buffer-overflow /home/kery-qi/yf/gpac/src/filters/reframe_amr.c:457:9 in amrdmx_process`
- Relevant stack/source frames: `amrdmx_process` at `src/filters/reframe_amr.c:457`; `gf_filter_process_task` at `src/filter_core/filter.c:3253`; `gf_fs_run` at `src/filter_core/filter_session.c:2726`; `gpac_main` at `applications/gpac/gpac.c:1585`

The same PoC was run twice with ASan detections in:

- `/home/kery-qi/yf/gpac/row-validation-output/case-043/runs/20260603T095632Z.run.json`
- `/home/kery-qi/yf/gpac/row-validation-output/case-043/runs/20260603T095742Z.run.json`

An earlier `fin:pck` attempt without `src=null` triggered an unrelated UBSan issue in `src/filters/in_file.c` before `rfamr`; that run is not used as confirmation.

## Reasoning

The PoC injects a short file packet with AMR extension metadata into the sanitizer-built `gpac` filter graph and explicitly routes it through `rfamr`. In `amrdmx_process`, `ctx->skip_magic` is initially true. The function compares the packet start against known magic values, then unconditionally executes `start += ctx->start_offset` and `remain -= ctx->start_offset`. For a packet shorter than the default six-byte AMR offset, the unsigned `remain` value underflows and the parser enters `while (remain)`. The subsequent `toc = start[0]` reads beyond the allocated packet buffer and ASan reports a heap-buffer-overflow in the suspected function.

This validates the integer-overflow hypothesis because the unchecked unsigned subtraction is the enabling defect, and the sanitizer report links the resulting out-of-bounds read directly to `amrdmx_process`.

## Limitations

The PoC uses GPAC's `fin:pck` packet-injection option instead of a physical media file because a tiny `.amr` file run did not connect a consuming filter and did not exercise the vulnerable path. The confirming evidence still comes from the sanitizer-built executable and its normal filter graph, not from a custom harness.

## Remediation Hint

Before advancing past `ctx->start_offset` or `ctx->resume_from`, check that `remain` is at least the offset. If the first packet is shorter than the required magic/header skip, preserve the partial state or drop/report the malformed packet without subtracting from `remain`.
