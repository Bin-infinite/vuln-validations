# case-031 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `cmd_print` at `libr/core/cmd_print.inc.c:7058`
- Reason: Running the sanitizer-built radare2 executable with the `pb 0x10000000` print command reaches `cmd_print`, computes `len * 8` in a signed `int`, and UBSan reports that `268435456 * 8` cannot be represented.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build
- Confirming executable: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Executable SHA-256: ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8
- Core library SHA-256: f60115f1b7d171470f8dc32e6da095dab84657a1892881e3678cc3dfc4ab7145
- Sanitizer family: ASan/UBSan build; confirming evidence is UBSan

## Validation Mode

- Mode: executable-poc
- Mode reason: `cmd_print` is compiled into `libr_core` and is reached through the real radare2 command interpreter in the provided sanitizer build. The final evidence therefore comes from running the sanitizer-built `radare2` executable with a crafted command script.
- Confirming target: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: not applicable; the executable command surface can reach the vulnerable code directly.
- Related library: not applicable
- Related library API/entrypoint: not applicable
- Harness design rationale: not applicable
- Harness evidence role: not applicable

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-031
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-031/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-031/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-031/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-031/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-031/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-031/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/radare2 and /home/kery-qi/yf/radare2/build

## Case

- ID: case-031
- File: libr/core/cmd_print.inc.c
- Function: cmd_print
- Type: Integer Overflow
- Notes: CSV row 31 supplied no additional notes.

## PoC

- Files: /home/kery-qi/yf/radare2/row-validation-output/case-031/inputs/pb-int-overflow.r2; /home/kery-qi/yf/radare2/row-validation-output/case-031/pocs/run-pb-int-overflow.sh
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/radare2/row-validation-output/case-031 --cwd /home/kery-qi/yf/radare2/row-validation-output/case-031 --timeout 45 -- /home/kery-qi/yf/radare2/row-validation-output/case-031/pocs/run-pb-int-overflow.sh`
- Direct executable command inside script: `/home/kery-qi/yf/radare2/build/binr/radare2/radare2 -q -n -N -e scr.color=0 -e scr.interactive=false -i /home/kery-qi/yf/radare2/row-validation-output/case-031/inputs/pb-int-overflow.r2 malloc://1`
- Working directory: /home/kery-qi/yf/radare2/row-validation-output/case-031
- Environment: script exports `ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`, and `LSAN_OPTIONS=detect_leaks=0`; helper-captured environment is recorded in each run JSON.
- Timeout: 45 seconds

## Evidence

- Run logs: /home/kery-qi/yf/radare2/row-validation-output/case-031/runs/20260603T173133Z.stderr.txt; /home/kery-qi/yf/radare2/row-validation-output/case-031/runs/20260603T173203Z.stderr.txt
- Exit code: 0 in both captured runs
- Sanitizer kind: UBSan
- Relevant excerpt: `../libr/core/cmd_print.inc.c:7058:25: runtime error: signed integer overflow: 268435456 * 8 cannot be represented in type 'int'`
- Relevant stack/source frames: `cmd_print` at `libr/core/cmd_print.inc.c:7058`, called from `r_core_cmd_subst_i` at `libr/core/cmd.c:5386`, then `r_core_cmd_file` at `libr/core/cmd.c:6552`, then `run_commands` at `libr/main/radare2.c:386`.

## Reasoning

The PoC script first raises the runtime block-size limit with `bm 0x20000000`, then executes `pb 0x10000000`. In `cmd_print`, the parsed length is `268435456`. The `pb` case computes `const int size = len * 8` at line 7058. That multiplication overflows signed 32-bit `int`, producing the UBSan diagnostic in both captured executable runs. The subsequent failed allocation of `-2147483648` bytes is a consequence of the same overflowed value, but the confirmation is based on the UBSan source-location report.

The binary also emits unrelated UBSan function-pointer diagnostics during startup and shutdown. Those are not used as evidence for this case. The confirming diagnostic is tied directly to the suspected file and function.

## Limitations

The PoC temporarily allows a large block size and may allocate/read a 256 MiB block before reaching the overflow. This validates the sanitizer-detectable integer overflow path but does not attempt to prove exploitability beyond the undefined signed arithmetic and its immediate allocation consequence.

## Remediation Hint

Before multiplying print lengths by 8, validate that `len <= INT_MAX / 8`, or compute the byte count in `size_t`/`ut64` with an explicit overflow check and reject values that exceed the supported allocation and output limits.
