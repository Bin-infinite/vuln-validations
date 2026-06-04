# case-004 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan stack-buffer-overflow
- Reason: A crafted PDF-like input with 33 separated `JPXDecode` markers causes `tests/pdf2jp2.c::main` to write past the fixed 32-entry `offsets` stack array at line 88.

## Target

- Repository: /home/kery-qi/yf/openjpeg
- Commit: 6c4a29b00211eb0430fa0e5e890f1ce5c80f409f
- Worktree dirty at init: True
- Supplied sanitizer binary path: /home/kery-qi/yf/openjpeg/build/bin
- Supplied binary SHA-256: None, because the supplied path is a directory
- Supplied directory contents inspected: `opj_compress`, `opj_decompress`, `opj_dump`, and `libopenjp2.so.2.5.4`
- Confirming executable: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/build/pdf2jp2_asan
- Confirming executable SHA-256: f97a00733eda6fe28c71667ed13d369e70b411f54df72a955be8f12af45068a6
- Sanitizer family: ASan

## Validation Mode

- Mode: executable-poc
- Mode reason: `tests/pdf2jp2.c` defines a standalone `main` and is not a library API. The repository has a commented-out `add_executable(pdf2jp2 pdf2jp2.c)` line in `tests/CMakeLists.txt`, and the supplied sanitizer build directory does not contain `pdf2jp2`, so the standalone executable was compiled with ASan in this case workspace and run directly with a crafted input.
- Confirming target: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/build/pdf2jp2_asan
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: Not used; the proof runs the standalone `pdf2jp2` executable source directly.
- Related library: Not applicable; this case targets executable-contained code in `tests/pdf2jp2.c`.
- Related library API/entrypoint: Not applicable; the entrypoint is `main`.
- Harness design rationale: Not used.
- Harness evidence role: Not used.

## Workspace

- Output directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004
- Workspace directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/workspace
- Build directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/build
- PoC directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/pocs
- Input directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/inputs
- Run directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/runs
- Artifact directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/artifacts
- Shared read-only artifacts: source checkout at /home/kery-qi/yf/openjpeg and supplied sanitizer build directory at /home/kery-qi/yf/openjpeg/build/bin

## Case

- ID: case-004
- File: tests/pdf2jp2.c
- Function: main
- Type: Buffer Overflow
- Notes: CSV row 4 supplied as JSON: `{"file":"tests/pdf2jp2.c","function":"main","id":"case-004","type":"Buffer Overflow"}`

## PoC

- Generator: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/pocs/make_many_jpxdecode_pdf.py
- Generator SHA-256: 78edda8294183561bb1f56f56855bc7fb9fb8d6bd2a40e60d58b59621bcd3f40
- Run script: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/pocs/run_pdf2jp2_poc.sh
- Run script SHA-256: a1cce06e223bce289559b0006c9a18a462391c38c47655e3eb592bf6030c03a4
- Input: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/inputs/many_jpxdecode.pdf
- Input SHA-256: 0904c4cc1a74e47444a578330d2c0b9d2cd506773587657748d447f487cd2c66
- Build command: `cc -g -O1 -fsanitize=address -fno-omit-frame-pointer /home/kery-qi/yf/openjpeg/tests/pdf2jp2.c -o /home/kery-qi/yf/openjpeg/row-validation-output/case-004/build/pdf2jp2_asan`
- Confirming command: `/home/kery-qi/yf/openjpeg/row-validation-output/case-004/build/pdf2jp2_asan /home/kery-qi/yf/openjpeg/row-validation-output/case-004/inputs/many_jpxdecode.pdf`
- Working directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-004
- Environment: validator defaults, including `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`
- Timeout: 10 seconds

## Evidence

- Run count: 3 captured sanitizer runs
- Representative run JSON: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/runs/20260603T173540Z.run.json
- Representative stderr: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/runs/20260603T173540Z.stderr.txt
- Reproduction run JSON: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/runs/20260603T173542Z.run.json
- Reproduction stderr: /home/kery-qi/yf/openjpeg/row-validation-output/case-004/runs/20260603T173542Z.stderr.txt
- Exit code: -6 in the representative and reproduction runs
- Sanitizer kind: ASan
- Relevant excerpt: `ERROR: AddressSanitizer: stack-buffer-overflow`; `WRITE of size 8`; `SUMMARY: AddressSanitizer: stack-buffer-overflow /home/kery-qi/yf/openjpeg/tests/pdf2jp2.c:88 in main`
- Relevant stack/source frames: `#0 main /home/kery-qi/yf/openjpeg/tests/pdf2jp2.c:88`; frame object report shows `[64, 320) 'offsets' (line 55) <== Memory access at offset 320 overflows this variable`
- Source link: /home/kery-qi/yf/openjpeg/tests/pdf2jp2.c:88

## Reasoning

`main` declares `long offsets[NUMJP2]` with `NUMJP2` fixed at 32. Each time the read loop finds `JPXDecode`, it executes `offsets[c++] = ...` with no check that `c < NUMJP2`. The PoC places 33 `JPXDecode` markers across separate read windows so the loop records one match per window. On the 33rd match, the write goes one element past `offsets`. ASan reports a stack-buffer-overflow at the exact assignment in the suspected function and identifies `offsets` as the overflowed stack object, so the evidence validates this buffer-overflow case.

## Limitations

The supplied sanitizer build directory did not include a prebuilt `pdf2jp2` executable; the repository's `tests/CMakeLists.txt` has the `pdf2jp2` target commented out. The confirming run therefore uses a case-local ASan build of the standalone executable source, not one of the supplied `opj_*` binaries. The defect is still tied directly to the target file and function.

## Remediation Hint

Before storing into `offsets`, check `c < NUMJP2`; either reject additional JPX streams, grow the offsets storage dynamically, or process each match immediately without accumulating more than the fixed capacity.
