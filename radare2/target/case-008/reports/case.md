# case-008 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `libr/core/cmd_anal.inc.c:9857`
- Reason: The crafted `aos 268435456` command causes `cmd_anal_opcode`, the immediate caller of `core_anal_bytes`, to compute `l *= 8` in signed `int`; UBSan reports that `268435456 * 8` cannot be represented.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Sanitizer binary input: /home/kery-qi/yf/radare2/build
- Confirming executable: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Confirming executable SHA-256: ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8
- Sanitizer family: ASan and UBSan instrumentation present; UBSan is the relevant sanitizer for this case.

## Validation Mode

- Mode: executable-poc
- Mode reason: `core_anal_bytes` is compiled into libr_core and reached by the `radare2` executable command dispatcher through analysis commands such as `ao`, `aO`, and `a8`; the provided sanitizer target is the local build tree containing the `radare2` executable.
- Confirming target: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: Not used; the executable exposes the relevant command path directly.
- Related library: Not used; confirmation came from the sanitizer-built executable.
- Related library API/entrypoint: Not used; executable command `aos 268435456` drove the path.
- Harness design rationale: Not used.
- Harness evidence role: Not used.

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-008
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-008/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-008/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-008/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-008/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-008/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-008/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/radare2 source tree and /home/kery-qi/yf/radare2/build sanitizer build

## Case

- ID: case-008
- File: libr/core/cmd_anal.inc.c
- Function: core_anal_bytes
- Type: Integer Overflow
- Notes: CSV row 8 supplied only file, function, id, and vulnerability type.

## PoC

- Files: /home/kery-qi/yf/radare2/row-validation-output/case-008/pocs/run-overflow.sh; /home/kery-qi/yf/radare2/row-validation-output/case-008/inputs/onebyte.bin
- PoC script SHA-256: 973953f5b4945934168f1f18cf3f5e3c19106823720c3b439039414ddccbd180
- Input SHA-256: 06f961b802bc46ee168555f066d28f4f0e9afdf3f88174c1ee6f9de004fc30a0
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/radare2/row-validation-output/case-008 --cwd /home/kery-qi/yf/radare2 --timeout 20 -- /home/kery-qi/yf/radare2/row-validation-output/case-008/pocs/run-overflow.sh`
- Executable invocation inside script: `/home/kery-qi/yf/radare2/build/binr/radare2/radare2 -q -N -n -e scr.color=false -c "aos 268435456" -c "q" /home/kery-qi/yf/radare2/row-validation-output/case-008/inputs/onebyte.bin`
- Working directory: /home/kery-qi/yf/radare2
- Environment: The validator captured sanitizer defaults in run JSON. The PoC script overrides `UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=0`, `ASAN_OPTIONS=abort_on_error=0:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, and `LSAN_OPTIONS=detect_leaks=0` so known startup UBSan noise does not abort before the target command executes.
- Timeout: 20 seconds

## Evidence

- Run log: /home/kery-qi/yf/radare2/row-validation-output/case-008/runs/20260603T170053Z.stderr.txt
- Repeated run log: /home/kery-qi/yf/radare2/row-validation-output/case-008/runs/20260603T170054Z.stderr.txt
- Captured runs: 3 total; 2 confirming runs after the sanitizer environment adjustment.
- Exit code: 0 for both confirming runs
- Sanitizer kind: UBSan
- Relevant excerpt: `../libr/core/cmd_anal.inc.c:9857:6: runtime error: signed integer overflow: 268435456 * 8 cannot be represented in type 'int'`
- Relevant stack/source frames:
  - `cmd_anal_opcode` at /home/kery-qi/yf/radare2/build/../libr/core/cmd_anal.inc.c:9857:6
  - `cmd_anal` at /home/kery-qi/yf/radare2/build/../libr/core/cmd_anal.inc.c:16135:3
  - `run_commands` at /home/kery-qi/yf/radare2/build/../libr/main/radare2.c:398:3
  - Subsequent execution reaches `core_anal_bytes` at /home/kery-qi/yf/radare2/build/../libr/core/cmd_anal.inc.c:2609:9 from `cmd_anal_opcode` at line 9864.
- Source link to suspected code: `cmd_anal_opcode` parses `aos` count at `libr/core/cmd_anal.inc.c:9852-9857`, multiplies it by 8, and calls `core_anal_bytes` at `libr/core/cmd_anal.inc.c:9864`; `core_anal_bytes` begins at `libr/core/cmd_anal.inc.c:2563`.

## Reasoning

The case is sanitizer-capturable with UBSan because it is a signed integer overflow. The command `aos 268435456` enters `cmd_anal_opcode` via the real `radare2` executable command dispatcher. `r_num_get` returns `268435456`, it is stored as `int l`, and the code executes `l *= 8`; this overflows signed 32-bit `int` because the mathematical result is `2147483648`. UBSan reports the overflow at `libr/core/cmd_anal.inc.c:9857`.

The diagnostic is in `cmd_anal_opcode`, not inside the body of `core_anal_bytes`, but it is the immediate caller that computes the block size and then invokes `core_anal_bytes` at line 9864. The validator accepts source/stack linkage through the suspected function or an immediate caller, and the confirming run also shows the path continuing into `core_anal_bytes`.

## Limitations

The sanitizer build emits unrelated UBSan function-pointer diagnostics during startup and command execution, including in sdb, config, list, and arch callback code. Those diagnostics are not used as confirmation. Leak checking was disabled for this integer-overflow validation because a plain `radare2 -v` also reports unrelated shutdown leaks.

The overflow is validated through the `aos` command path. Other callers of `core_anal_bytes`, such as `aO` and `a8`, were not exhaustively tested because this single case only required one minimal reproducible sanitizer finding tied to the suspected path.

## Remediation Hint

Validate the user-controlled count before scaling it by 8. Use a checked conversion and multiplication, or compare `l` against `INT_MAX / 8` before `l *= 8`; reject or clamp oversized counts before calling `r_core_block_size` and `core_anal_bytes`.
