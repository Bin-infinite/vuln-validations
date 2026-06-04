# case-012 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported division by zero in `rebase_bytes_v2`; ASan then reported FPE at the same source location.
- Reason: `rebase_bytes_v2` divides and takes modulo by `rebase_info->page_size` without checking for zero, and the harness drives that field to zero using a minimal dyld-cache slide-info v2 setup.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build
- Binary SHA-256: directory input; confirming library `/home/kery-qi/yf/radare2/build/libr/io/libr_io.so.6.0.0` SHA-256 `39f67e4e3d036db333f20122b9cad18bab47fc4052a97994e73d3255ae5ff015`; executable `/home/kery-qi/yf/radare2/build/binr/radare2/radare2` SHA-256 `ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8`
- Sanitizer family: ASan and UBSan (`nm -D` shows `__asan_*` and `__ubsan_*` symbols in `libr_io.so.6.0.0`)

## Validation Mode

- Mode: library-harness
- Mode reason: The suspected function is internal library/plugin code compiled into `libr_io.so.6.0.0`. The sanitized `radare2` executable links this library, but its registered IO plugin list does not expose `dsc`, so the executable could not open `dsc://` as a confirming input surface in this build.
- Confirming target: `/home/kery-qi/yf/radare2/row-validation-output/case-012/build/harness_rebase_v2`
- Auxiliary harness used: no; the harness is the confirming evidence for this library-mode case.

## Harness Details

- Harness used: yes
- Harness necessity: `rebase_bytes_v2` is a static internal entrypoint of the `dsc` IO plugin, and the sanitized executable in this checkout does not register `dsc://`; a library harness is necessary to reach the compiled library code for this case.
- Related library: `/home/kery-qi/yf/radare2/build/libr/io/libr_io.so.6.0.0` and source file `/home/kery-qi/yf/radare2/libr/io/p/io_dsc.c`
- Related library API/entrypoint: internal `rebase_bytes_v2(RIODscSlice *, RDyldRebaseInfo2 *, ut8 *, ut64, int, ut64)` included from the original source file.
- Harness design rationale: The harness includes the original `io_dsc.c`, constructs the minimum `RIODscSlice` and `RDyldRebaseInfo2` state, sets `page_size` to zero, and calls `rebase_bytes_v2` with an 8-byte buffer so execution reaches the divisor at `io_dsc.c:1197`.
- Harness evidence role: confirming evidence; the sanitizer stack frames point to the original `libr/io/p/io_dsc.c` function and the harness caller.

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-012
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-012/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-012/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-012/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-012/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-012/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-012/artifacts
- Shared read-only artifacts: repository checkout `/home/kery-qi/yf/radare2` and sanitized build directory `/home/kery-qi/yf/radare2/build`

## Case

- ID: case-012
- File: libr/io/p/io_dsc.c
- Function: rebase_bytes_v2
- Type: Divide By Zero
- Notes: CSV row JSON only provided file, function, id, and type.

## PoC

- Files: `/home/kery-qi/yf/radare2/row-validation-output/case-012/pocs/make_dsc_page_size_zero.py`, `/home/kery-qi/yf/radare2/row-validation-output/case-012/pocs/harness_rebase_v2.c`, `/home/kery-qi/yf/radare2/row-validation-output/case-012/pocs/run_poc.sh`, `/home/kery-qi/yf/radare2/row-validation-output/case-012/inputs/dsc-page-size-zero.cache`
- Input SHA-256: `0c626cef7e05f37313595d20d5988a5fe7ae05a286d777d23eae7d4b300c97f3`
- Harness SHA-256: `a2e655fd991102930fd6affde5d7f25bd5477bceaadede5a64e62bd2a68528d8`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/radare2/row-validation-output/case-012 --cwd /home/kery-qi/yf/radare2 --timeout 10 -- /home/kery-qi/yf/radare2/row-validation-output/case-012/pocs/run_poc.sh`
- Working directory: `/home/kery-qi/yf/radare2`
- Environment: run JSON captured sanitizer defaults; `run_poc.sh` sets `ASAN_OPTIONS=detect_leaks=0:abort_on_error=0` and `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1` for the harness process.
- Timeout: 10 seconds

## Evidence

- Run log: `/home/kery-qi/yf/radare2/row-validation-output/case-012/runs/20260603T171306Z.stderr.txt`
- Repeated run log: `/home/kery-qi/yf/radare2/row-validation-output/case-012/runs/20260603T171318Z.stderr.txt`
- Exit code: 1 in both confirming runs
- Sanitizer kind: UBSan division-by-zero, followed by ASan FPE
- Relevant excerpt: `/home/kery-qi/yf/radare2/libr/io/p/io_dsc.c:1197:36: runtime error: division by zero`
- Relevant stack/source frames: `rebase_bytes_v2` at `/home/kery-qi/yf/radare2/libr/io/p/io_dsc.c:1197:36`; caller `main` at `/home/kery-qi/yf/radare2/row-validation-output/case-012/pocs/harness_rebase_v2.c:35:2`

## Reasoning

The source at `libr/io/p/io_dsc.c:1197-1199` computes `page_index = offset_in_data / rebase_info->page_size`, `page_offset = offset_in_data % rebase_info->page_size`, and `to_next_page = rebase_info->page_size - page_offset`. `get_rebase_info` copies `cache_slide2_t.page_size` into `rebase_info->page_size` without a zero check. The PoC sets this field to zero and reaches the first division in `rebase_bytes_v2`, producing a sanitizer diagnostic tied directly to the suspected file and function. The result is reproducible across two captured runs.

## Limitations

The sanitized CLI executable could not be used as the confirming path because this build did not register the `dsc` IO plugin even though the code is present in `libr_io.so.6.0.0`. The report therefore confirms the sanitizer-detectable defect in library-harness mode. The harness targets the internal function directly rather than exercising full dyld-cache parsing.

## Remediation Hint

Reject or ignore slide-info v2/v4 records with `page_size == 0` before constructing `RDyldRebaseInfo2`, and defensively guard `rebase_bytes_v2` against zero `rebase_info->page_size` before division or modulo.
