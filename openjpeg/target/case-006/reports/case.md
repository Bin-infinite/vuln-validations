# case-006 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan stack-buffer-overflow
- Reason: A real run of the sanitizer-built `opj_compress` executable with an oversized `-OutFor` argument writes past the 50-byte `outformat` stack buffer in `parse_cmdline_encoder`.

## Target

- Repository: /home/kery-qi/yf/openjpeg
- Commit: 6c4a29b00211eb0430fa0e5e890f1ce5c80f409f
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/openjpeg/build/bin/opj_compress
- Binary SHA-256: 979a9d278c30d96caa1c2b7118e783cf77b62ee2fdf640ce2714760e26495525
- Shared library SHA-256: cb51bb7b1bbf86bd320d321359b164f9af31f62e501b81453800053776f58ad5
- Sanitizer family: ASan

## Validation Mode

- Mode: executable-poc
- Mode reason: `parse_cmdline_encoder` is a static function compiled into the `opj_compress` CLI executable, and the vulnerable path is reached through command-line option parsing.
- Confirming target: /home/kery-qi/yf/openjpeg/build/bin/opj_compress
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not used; executable-contained code was validated through the sanitizer-built executable.
- Related library: Not used
- Related library API/entrypoint: Not used
- Harness design rationale: Not used
- Harness evidence role: Not used

## Workspace

- Output directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006
- Workspace directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/workspace
- Build directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/build
- PoC directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/pocs
- Input directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/inputs
- Run directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/runs
- Artifact directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/artifacts
- Shared read-only artifacts: repository checkout and sanitizer build under /home/kery-qi/yf/openjpeg/build/bin

## Case

- ID: case-006
- File: src/bin/jp2/opj_compress.c
- Function: parse_cmdline_encoder
- Type: Buffer Overflow
- Notes: CSV row supplied only file, function, id, and type.

## PoC

- Files: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/pocs/run_outfor_overflow.sh; /home/kery-qi/yf/openjpeg/row-validation-output/case-006/inputs/outfor_arg.txt
- Input SHA-256: 343e5e20e286dac1872b65cc26fc875d6083f0724d359ba1b3ef47c2c7fe5aa4
- Script SHA-256: 899357dd2336ba209767df90a753548e38d67140dc2f87a87b6cbe132af45f43
- Command: `/home/kery-qi/yf/openjpeg/row-validation-output/case-006/pocs/run_outfor_overflow.sh`
- Equivalent direct command: `/home/kery-qi/yf/openjpeg/build/bin/opj_compress -OutFor AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA`
- Working directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-006
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `MSAN_OPTIONS=halt_on_error=1:symbolize=1`, `TSAN_OPTIONS=halt_on_error=1`, `LSAN_OPTIONS=detect_leaks=0`
- Timeout: 10 seconds

## Evidence

- Run logs: /home/kery-qi/yf/openjpeg/row-validation-output/case-006/runs/20260603T173422Z.stderr.txt; /home/kery-qi/yf/openjpeg/row-validation-output/case-006/runs/20260603T173507Z.stderr.txt; /home/kery-qi/yf/openjpeg/row-validation-output/case-006/runs/20260603T173509Z.stderr.txt
- Captured runs: 4 total, 3 sanitizer-detected confirming runs. The first captured run used GNU-style `--OutFor`, which this program treats as an invalid option.
- Exit code: -6 for each confirming run
- Sanitizer kind: ASan
- Relevant excerpt: `ERROR: AddressSanitizer: stack-buffer-overflow`; `WRITE of size 66`; frame `parse_cmdline_encoder /home/kery-qi/yf/openjpeg/src/bin/jp2/opj_compress.c:712:13`
- Relevant stack/source frames: `vsprintf`, `sprintf`, `parse_cmdline_encoder`, `main`
- Source link: /home/kery-qi/yf/openjpeg/src/bin/jp2/opj_compress.c:710 declares `char outformat[50]`; line 712 calls `sprintf(outformat, ".%s", of)` without bounding the option length.

## Reasoning

The executable-level PoC reaches the `-OutFor` option handler in `parse_cmdline_encoder`. That handler copies a dot plus the user-controlled option value into a fixed 50-byte stack array with unbounded `sprintf`. The 64-byte argument causes a 66-byte write including the dot and terminator, and ASan reports the overflow in the target function and file before any image input is needed. This directly validates the CSV hypothesis as a sanitizer-detectable stack buffer overflow in executable-contained code.

## Limitations

The proof covers the command-line parser path for `opj_compress` and does not evaluate other option handlers. The repository was dirty at initialization because build and validation-output artifacts were present. No custom harness was used.

## Remediation Hint

Replace the unbounded `sprintf` in the `-OutFor` handler with a bounded copy/format operation, reject oversized format strings before constructing `outformat`, or avoid the fixed-size temporary buffer when determining the output format.
