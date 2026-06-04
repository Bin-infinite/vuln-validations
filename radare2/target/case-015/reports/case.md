# case-015 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-buffer-overflow in `r_bin_java_line_number_table_attr_new`
- Reason: A 6-byte `LineNumberTable` attribute buffer reaches `shlr/java/class.c:3761`, where the function reads `buffer[6]` and `buffer[7]` without first requiring `sz >= 8`.

## Target

- Repository: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- Worktree dirty at init: True
- Binary: `/home/kery-qi/yf/radare2/build`
- Binary SHA-256: None; the supplied binary path is a build directory. Confirming harness SHA-256: `d04d0634b5d17e85453f47640a0ec6d9fec53ccc0a3e89d40278c2c4b8fa66fb`
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer build flags were present; the confirming diagnostic is ASan.

## Validation Mode

- Mode: library-harness
- Mode reason: `r_bin_java_line_number_table_attr_new` is an exported Java class-parser library routine from `shlr/libr2java.a`. The tested boundary condition is the routine's direct buffer-size contract, so a harness is the appropriate confirming target.
- Confirming target: `/home/kery-qi/yf/radare2/row-validation-output/case-015/build/line_number_table_oob_harness`
- Auxiliary harness used: no; the harness is the confirming evidence for this library case.

## Harness Details

- Harness used: yes
- Harness necessity: The function depends on Java parser global state for constant-pool name resolution. The harness initializes that state with a minimal in-memory class containing the `LineNumberTable` UTF-8 constant, then calls the target parser with an exact 6-byte heap allocation to expose the API boundary read.
- Related library: `/home/kery-qi/yf/radare2/build/shlr/libr2java.a`
- Related library API/entrypoint: `r_bin_java_line_number_table_attr_new(RBinJavaObj *bin, ut8 *buf, ut64 sz, ut64 buf_offset)`
- Harness design rationale: The harness avoids unrelated CLI parser copying and allocation behavior. It supplies a valid attribute header but no bytes for `line_number_table_length`, matching the shortest buffer accepted by the target's `if (sz < 6)` guard.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: `/home/kery-qi/yf/radare2/row-validation-output/case-015`
- Workspace directory: `/home/kery-qi/yf/radare2/row-validation-output/case-015/workspace`
- Build directory: `/home/kery-qi/yf/radare2/row-validation-output/case-015/build`
- PoC directory: `/home/kery-qi/yf/radare2/row-validation-output/case-015/pocs`
- Input directory: `/home/kery-qi/yf/radare2/row-validation-output/case-015/inputs`
- Run directory: `/home/kery-qi/yf/radare2/row-validation-output/case-015/runs`
- Artifact directory: `/home/kery-qi/yf/radare2/row-validation-output/case-015/artifacts`
- Shared read-only artifacts: repository build directory `/home/kery-qi/yf/radare2/build`

## Case

- ID: case-015
- File: `shlr/java/class.c`
- Function: `r_bin_java_line_number_table_attr_new`
- Type: Out-of-bounds Read
- Notes: CSV row 15 supplied no extra notes.

## PoC

- Files: `/home/kery-qi/yf/radare2/row-validation-output/case-015/pocs/line_number_table_oob_harness.c`, `/home/kery-qi/yf/radare2/row-validation-output/case-015/pocs/run_harness.sh`
- Harness source SHA-256: `1eafaa71d442971c99f8a7a790f7399c6586490fcce79442587b8d35b1b330a1`
- Run script SHA-256: `7e7be7c651b34341e2a4c4da33a17756f8bb0c2801e693c738f9a607a957c1a3`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/radare2/row-validation-output/case-015 --cwd /home/kery-qi/yf/radare2 --timeout 20 -- /home/kery-qi/yf/radare2/row-validation-output/case-015/pocs/run_harness.sh`
- Working directory: `/home/kery-qi/yf/radare2`
- Environment: captured by the run JSON; relevant settings include `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1` and `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Timeout: 20 seconds

## Evidence

- Run logs: `/home/kery-qi/yf/radare2/row-validation-output/case-015/runs/20260603T171136Z.stderr.txt` and `/home/kery-qi/yf/radare2/row-validation-output/case-015/runs/20260603T171153Z.stderr.txt`
- Exit code: 134 for both confirming runs
- Run count: 3 captured runs total; 2 confirming ASan runs after fixing the loader path
- Sanitizer kind: AddressSanitizer
- Relevant excerpt: `ERROR: AddressSanitizer: heap-buffer-overflow`, `READ of size 1`, and `SUMMARY: AddressSanitizer: heap-buffer-overflow /home/kery-qi/yf/radare2/build/../shlr/java/class.c:3761 in r_bin_java_line_number_table_attr_new`
- Relevant stack/source frames: `r_bin_java_line_number_table_attr_new` at `shlr/java/class.c:3761`; harness caller at `pocs/line_number_table_oob_harness.c:45`; allocation of the 6-byte buffer at `pocs/line_number_table_oob_harness.c:34`
- Allocation boundary: ASan reports the faulting address as 1 byte after a 6-byte heap region.
- Source link: `/home/kery-qi/yf/radare2/shlr/java/class.c:3761`

## Reasoning

The function accepts `sz == 6`, creates the default attribute object from the 6-byte header, advances `offset` to 6, and immediately reads a Java `ushort` at `buffer + offset`. A `ushort` read at offset 6 requires bytes 6 and 7, but the provided buffer has valid indexes only 0 through 5. ASan reports the read in the suspected function and ties it directly to the crafted 6-byte allocation, so the reported out-of-bounds read is validated.

## Limitations

This validation confirms the sanitizer-detectable library boundary bug through a harness. It does not claim that the current `rabin2` or `radare2` CLI path exposes the same ASan redzone, because those paths may copy class attributes into larger temporary buffers before dispatching nested parsers. The first captured run failed only because the harness binary could not locate `libr_util.so.6.0.0`; the run script was then fixed and the ASan finding reproduced twice.

## Remediation Hint

Require `sz >= 8` before reading `line_number_table_length`, and inside the table-entry loop check that `offset + 4 <= sz` before reading `start_pc` and `line_number`. Prefer replacing the manual macro reads with bounded read helpers for this parser family.
