# case-008 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `opj_j2k_get_tile`
- Reason: The sanitizer-built `opj_decompress` executable reaches `src/lib/openjp2/j2k.c:12497` through `opj_get_decoded_tile(..., tile_index=1)` and reports signed integer overflow in the suspected function on repeated runs.

## Target

- Repository: /home/kery-qi/yf/openjpeg
- Commit: 6c4a29b00211eb0430fa0e5e890f1ce5c80f409f
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/openjpeg/build/bin
- Confirming executable: /home/kery-qi/yf/openjpeg/build/bin/opj_decompress
- Executable SHA-256: 80c40c53e9f7d1eee58e402901ba44848a07e073b0facfe73535d52c6712bc7c
- Instrumented library: /home/kery-qi/yf/openjpeg/build/bin/libopenjp2.so.2.5.4
- Library SHA-256: cb51bb7b1bbf86bd320d321359b164f9af31f62e501b81453800053776f58ad5
- Sanitizer family: ASan and UBSan (`-fsanitize=address,undefined` in `build/CMakeCache.txt`)

## Validation Mode

- Mode: executable-poc
- Mode reason: `opj_j2k_get_tile` is library code, but the provided validation target includes the real `opj_decompress` executable, and the normal CLI tile-decode path reaches the function through `-t`.
- Confirming target: /home/kery-qi/yf/openjpeg/build/bin/opj_decompress
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not applicable; the executable exposes the required JPEG 2000 tile decode input surface.
- Related library: /home/kery-qi/yf/openjpeg/build/bin/libopenjp2.so.2.5.4
- Related library API/entrypoint: `opj_get_decoded_tile`, which dispatches to `opj_j2k_get_tile`
- Harness design rationale: Not applicable; the PoC is a crafted J2K input consumed by `opj_decompress`.
- Harness evidence role: None

## Workspace

- Output directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008
- Workspace directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/workspace
- Build directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/build
- PoC directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/pocs
- Input directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/inputs
- Run directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/runs
- Artifact directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/artifacts
- Shared read-only artifacts: repository checkout and sanitizer build under /home/kery-qi/yf/openjpeg/build

## Case

- ID: case-008
- File: src/lib/openjp2/j2k.c
- Function: opj_j2k_get_tile
- Type: Integer Overflow
- Notes: CSV row 8 supplied no extra notes.

## PoC

- Files: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/pocs/generate_case008_poc.py; /home/kery-qi/yf/openjpeg/row-validation-output/case-008/pocs/run_case008.sh; /home/kery-qi/yf/openjpeg/row-validation-output/case-008/inputs/case008_tile_overflow.j2k
- Input SHA-256: 2968064cf3b757e0b2de0016b0a80ff6761353388ad43001d4ebd96b4080f17d
- Command: `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/openjpeg/row-validation-output/case-008 --cwd /home/kery-qi/yf/openjpeg/row-validation-output/case-008 --timeout 15 -- /home/kery-qi/yf/openjpeg/build/bin/opj_decompress -i /home/kery-qi/yf/openjpeg/row-validation-output/case-008/inputs/case008_tile_overflow.j2k -o /home/kery-qi/yf/openjpeg/row-validation-output/case-008/tmp/final-run-A.pgx -t 1 -quiet`
- Working directory: /home/kery-qi/yf/openjpeg/row-validation-output/case-008
- Environment: ASan defaults from the validator; `UBSAN_OPTIONS` records `halt_on_error=1:print_stacktrace=1:halt_on_error=0:print_stacktrace=1` so known earlier function-pointer-type UBSan reports do not stop execution before the target function.
- Timeout: 15 seconds

## Evidence

- Run log: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/runs/20260603T173749Z.stderr.txt
- Repeat run log: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/runs/20260603T173752Z.stderr.txt
- Run JSON: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/runs/20260603T173749Z.run.json
- Repeat run JSON: /home/kery-qi/yf/openjpeg/row-validation-output/case-008/runs/20260603T173752Z.run.json
- Exit code: 1 on both final confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/openjpeg/src/lib/openjp2/j2k.c:12497:69: runtime error: signed integer overflow: 0 - -2147483648 cannot be represented in type 'OPJ_INT32' (aka 'int')`
- Relevant stack/source frames: `opj_j2k_get_tile` at `src/lib/openjp2/j2k.c:12497`; caller `main` at `src/bin/jp2/opj_decompress.c:1601`; dispatch frame `opj_get_decoded_tile` at `src/lib/openjp2/openjpeg.c:628`
- Additional sanitizer context: The same run also reports known function-pointer-type UBSan diagnostics in OpenJPEG dispatch wrappers before and after the target call. They are not used as confirmation; the confirming diagnostic is the signed overflow inside `opj_j2k_get_tile`.

## Reasoning

The crafted codestream keeps a minimal valid J2K layout but mutates the SIZ marker to describe two horizontal tiles: `Xsiz=0xffffffff`, `XTsiz=0x80000000`, `Ysiz=1`, and `YTsiz=1`. Decoding tile 1 makes `opj_j2k_get_tile` compute component dimensions for a tile whose derived `x0` becomes `0x80000000`. At `j2k.c:12497`, the function subtracts the rounded signed value of that coordinate from zero, producing the UBSan report. Because the sanitizer diagnostic is emitted by the suspected function during a run of the sanitizer-built executable with the crafted input, this validates the integer-overflow case.

## Limitations

The executable also emits unrelated function-pointer-type UBSan reports in the OpenJPEG public dispatch layer. `UBSAN_OPTIONS=halt_on_error=0` was required so execution could continue to the tile-decoding path. The final verdict relies only on the repeated `j2k.c:12497` overflow reports in `opj_j2k_get_tile`.

## Remediation Hint

Avoid narrowing large unsigned image and tile coordinates to `OPJ_INT32` in `opj_j2k_get_tile`. Validate tile-derived component bounds before signed arithmetic, or use a wider checked type and reject SIZ/tile combinations that cannot be represented by the downstream component dimension calculations.
