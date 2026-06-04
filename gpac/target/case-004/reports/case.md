# case-004 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported a null pointer passed to a nonnull memcpy argument.
- Reason: The sanitizer-built gpac executable reaches nhmldump_send_frame, which passes a null packet data pointer with nonzero size to gf_bs_write_data at src/filters/write_nhml.c:882.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary directory from case input: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Confirming executable: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Confirming executable SHA-256: 0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229
- libgpac SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- GPAC version: 26.03-DEV-rev333-g1d334557b-master
- Sanitizer family: UBSan

## Validation Mode

- Mode: executable-poc
- Mode reason: write_nhml.c is compiled into libgpac and is exercised through the provided sanitizer-built gpac executable filter graph. Confirmation therefore comes from running that executable with crafted filter arguments.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac
- Auxiliary harness used: No

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-004
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-004/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-004/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-004/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-004/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-004/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-004/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac source tree and /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc sanitizer build

## Case

- ID: case-004
- File: src/filters/write_nhml.c
- Function: nhmldump_send_frame
- Type: Null Pointer Dereference
- Notes: CSV row 4 supplied only file, function, id, and type.

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-004/pocs/run_stpp_null_packet.sh; /home/kery-qi/yf/gpac/row-validation-output/case-004/inputs/poc-command.txt
- Generated output target: /home/kery-qi/yf/gpac/row-validation-output/case-004/inputs/stpp-null-packet.nhml
- Command: /home/kery-qi/yf/gpac/row-validation-output/case-004/pocs/run_stpp_null_packet.sh
- Effective executable command: LD_LIBRARY_PATH=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac 'fin:src=null:pck=10@0:ptime=1/1000:#CodecID=stpp:#StreamType=text' 'nhmlw:nhmlonly' -o /home/kery-qi/yf/gpac/row-validation-output/case-004/inputs/stpp-null-packet.nhml
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-004
- Environment: Captured in each run JSON; UBSAN_OPTIONS includes halt_on_error=1:print_stacktrace=1.
- Timeout: 10 seconds

## Evidence

- Run logs: /home/kery-qi/yf/gpac/row-validation-output/case-004/runs/20260603T030008Z.run.json and /home/kery-qi/yf/gpac/row-validation-output/case-004/runs/20260603T030032Z.run.json
- Exit code: -6 in both captured runs
- Sanitizer kind: UBSan
- Relevant excerpt: src/utils/bitstream.c:1184:56: runtime error: null pointer passed as argument 2, which is declared to never be null
- Relevant stack/source frames:
  - gf_bs_write_data at /home/kery-qi/yf/gpac/src/utils/bitstream.c:1184
  - nhmldump_send_frame at /home/kery-qi/yf/gpac/src/filters/write_nhml.c:882
  - nhmldump_process at /home/kery-qi/yf/gpac/src/filters/write_nhml.c:1028
  - gpac_main at /home/kery-qi/yf/gpac/applications/gpac/gpac.c:1585
- Source link to suspected code: /home/kery-qi/yf/gpac/src/filters/write_nhml.c:882
- Captured run count: 2 distinct run JSON files

## Reasoning

The executable PoC uses the built-in fin filter packet injection surface to create one text packet with pck=10@0, meaning a packet length of 10 bytes at address 0. It sets #CodecID=stpp and #StreamType=text, then routes the packet through nhmlw:nhmlonly. In nhmldump_process, gf_filter_pck_get_data returns the packet data pointer and size, then nhmldump_send_frame handles the STPP NHML-only branch. Because there is no SubSampleInfo property, line 882 writes the full packet payload with gf_bs_write_data(ctx->bs_w, data, data_size). UBSan reports that gf_bs_write_data reaches memcpy with a null second argument, and the captured stack includes nhmldump_send_frame at the exact line that passes the null data pointer. This validates the hypothesized null pointer dereference against the provided sanitizer-built executable.

## Limitations

The PoC uses GPAC filter packet injection rather than an external media file. This is still an executable input surface of the provided gpac binary and does not rely on a custom harness. The manifest binary path is a directory, so its SHA-256 is not available; hashes for the confirming gpac executable and libgpac shared library are recorded in artifacts/hashes.txt.

## Remediation Hint

In nhmldump_process or nhmldump_send_frame, reject or safely handle packets where data is NULL while data_size is nonzero before writing payload, checksums, subsamples, or event payloads. For the STPP NHML-only branch, avoid calling gf_bs_write_data with a null data pointer and return an error or emit an empty payload only when the size is zero.
