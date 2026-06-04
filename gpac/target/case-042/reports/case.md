# case-042 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-buffer-overflow in `gsfmx_send_packets`
- Reason: Running the sanitizer-built `gpac` executable with a real file input and `gsfmx:mpck=1` reproducibly drives `ctx->mpck - hdr_size` to wrap as an unsigned 32-bit value. The wrapped `to_write` reaches `memcpy` in `src/filters/mux_gsf.c:264`, producing a huge out-of-bounds read.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Provided binary path: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Confirming executable: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Confirming executable SHA-256: 0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229
- Related library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Sanitizer family: ASan and UBSan instrumentation present; confirming evidence is ASan.

## Validation Mode

- Mode: executable-poc
- Mode reason: `src/filters/mux_gsf.c` is compiled into the GPAC filter library and exercised by the provided sanitizer-built `gpac` executable through normal filter graph arguments.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not applicable; the executable exposes the vulnerable GSF muxer through `gsfmx`.
- Related library: Not applicable for a harness; the executed code is in `libgpac.so.16.16.0`.
- Related library API/entrypoint: Not applicable; the executable filter graph reaches `gsfmx_send_packets`.
- Harness design rationale: Not applicable.
- Harness evidence role: Not applicable.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-042
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-042/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-042/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-042/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-042/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-042/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-042/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac checkout and /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc build output

## Case

- ID: case-042
- File: src/filters/mux_gsf.c
- Function: gsfmx_send_packets
- Type: Integer Overflow
- Notes: The triggering arithmetic is unsigned 32-bit underflow in the `mpck` fragmentation path, followed by an ASan-detected oversized read.

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-042/inputs/tiny.bin, /home/kery-qi/yf/gpac/row-validation-output/case-042/pocs/run_gsfmx_mpck1.sh
- Input SHA-256: 4677942dfa3e74b5dea7484661a2485bb73ba422eb72d311fdb39372c019c615
- PoC script SHA-256: 239d358a0950d060c7a22e0433db2b6b688332efbfdc19f522ea44d840b56fb4
- Command: `/home/kery-qi/yf/gpac/row-validation-output/case-042/pocs/run_gsfmx_mpck1.sh`
- Equivalent command: `LD_LIBRARY_PATH=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac -noprog -no-probe "fin:src=/home/kery-qi/yf/gpac/row-validation-output/case-042/inputs/tiny.bin:block_size=4:ext=bin" "gsfmx:ext=bin:mpck=1" -o /home/kery-qi/yf/gpac/row-validation-output/case-042/runs/tiny-mpck1.gsf`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-042
- Environment: Captured by `validate_case.py`; ASAN_OPTIONS includes `abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, UBSAN_OPTIONS includes `halt_on_error=1:print_stacktrace=1`.
- Timeout: 10 seconds

## Evidence

- Confirming runs: 3 ASan-positive executable runs with the same PoC (`20260603T095616Z`, `20260603T095708Z`, `20260603T095713Z`)
- Non-confirming smoke run: `20260603T095532Z` used `mpck=0`, produced `/home/kery-qi/yf/gpac/row-validation-output/case-042/runs/tiny.gsf`, and had no sanitizer report.
- Unrelated run: `20260603T095426Z` used an earlier `fin:pck` attempt and hit UBSan in `src/filters/in_file.c`; it is not used as evidence for this case.
- Primary run log: /home/kery-qi/yf/gpac/row-validation-output/case-042/runs/20260603T095713Z.stderr.txt
- Primary run JSON: /home/kery-qi/yf/gpac/row-validation-output/case-042/runs/20260603T095713Z.run.json
- Exit code: -6
- Sanitizer kind: ASan
- Relevant excerpt: `ERROR: AddressSanitizer: heap-buffer-overflow`, `READ of size 4294967289`, `gsfmx_send_packets /home/kery-qi/yf/gpac/src/filters/mux_gsf.c:264:3`
- Relevant stack/source frames:
  - `gsfmx_send_packets`, /home/kery-qi/yf/gpac/src/filters/mux_gsf.c:264
  - `gsfmx_send_header`, /home/kery-qi/yf/gpac/src/filters/mux_gsf.c:701
  - `gsfmx_send_pid_config`, /home/kery-qi/yf/gpac/src/filters/mux_gsf.c:708
  - `gsfmx_configure_pid`, /home/kery-qi/yf/gpac/src/filters/mux_gsf.c:1074

## Reasoning

The target function computes packet fragmentation sizes using `u32` values. With `mpck=1`, the condition at `src/filters/mux_gsf.c:223` is true for the generated GSF header packet. The code then evaluates `ctx->mpck - hdr_size` at lines 225 and 226 even though `hdr_size` is larger than `mpck`, so the subtraction wraps to a value near `UINT32_MAX`. That wrapped value becomes `to_write`, and line 264 copies that many bytes from the internal bitstream buffer. ASan reports a heap-buffer-overflow in `gsfmx_send_packets`, with the read size matching the wrapped 32-bit result.

The PoC uses the provided sanitizer-built executable and a normal filter graph. No custom harness is involved, and the sanitizer stack links directly to the suspected file and function. The issue is therefore confirmed for this row.

## Limitations

The UBSan instrumentation in this build does not appear to include unsigned add/sub overflow handlers, so the arithmetic wrap is observed through the downstream ASan out-of-bounds read rather than a direct UBSan unsigned-integer-overflow diagnostic. The PoC demonstrates the `mpck < hdr_size` boundary; it does not exhaustively test all `mpck` values or encrypted packet paths.

## Remediation Hint

Reject or clamp `mpck` values that cannot hold the computed GSF header, and perform fragmentation arithmetic with checked bounds before subtracting `hdr_size` or allocating/copying. In particular, avoid `ctx->mpck - hdr_size` unless `ctx->mpck > hdr_size`, and ensure `to_write`, `hdr_size`, and `osize` cannot wrap.
