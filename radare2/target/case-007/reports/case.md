# case-007 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow / invalid left shift.
- Reason: The sanitizer-built `radare2` executable reaches `cmd_anal_opcode_bits` through the `aobj` command and reports that `numbers[word_change] <<= 1` overflows a signed `int`.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Binary SHA-256: ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8
- Related library: /home/kery-qi/yf/radare2/build/libr/core/libr_core.so.6.0.0
- Related library SHA-256: f60115f1b7d171470f8dc32e6da095dab84657a1892881e3678cc3dfc4ab7145
- Sanitizer family: UBSan, with ASan runtime also linked.

## Validation Mode

- Mode: executable-poc
- Mode reason: `cmd_anal_opcode_bits` is compiled into `libr_core` and is reached by the `ao` command family in the provided sanitizer-built `radare2` executable. The validation mode constraint therefore requires confirmation by running that executable.
- Confirming target: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: not applicable
- Related library: not applicable for confirmation; the vulnerable object code is reached through the executable's normal command dispatcher.
- Related library API/entrypoint: not applicable
- Harness design rationale: not applicable
- Harness evidence role: not applicable

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-007
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-007/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-007/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-007/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-007/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-007/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-007/artifacts
- Shared read-only artifacts: source checkout and sanitizer build under /home/kery-qi/yf/radare2

## Case

- ID: case-007
- File: libr/core/cmd_anal.inc.c
- Function: cmd_anal_opcode_bits
- Type: Integer Overflow
- Notes: CSV row 7.

## PoC

- Files:
  - /home/kery-qi/yf/radare2/row-validation-output/case-007/inputs/x86_mov_rip.bin
  - /home/kery-qi/yf/radare2/row-validation-output/case-007/pocs/run_case_007.sh
- Input SHA-256: ec35c860d586396d7e1e4221fdd85aec3eeb72ec321bcbfc7f858dadec7c04c4
- Input bytes: `48 8b 05 00 00 00 00 90 90 90 90 90 90 90 90 90`
- Command: `ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 build/binr/radare2/radare2 -q -n -e scr.color=0 -e asm.arch=x86 -e asm.bits=64 -c aobj -c q row-validation-output/case-007/inputs/x86_mov_rip.bin`
- Working directory: /home/kery-qi/yf/radare2
- Environment: leak detection disabled for signal clarity; UBSan configured to continue and print stack traces because the build emits unrelated startup UBSan diagnostics.
- Timeout: 20 seconds
- Reproducing runs: 2

## Evidence

- Run logs:
  - /home/kery-qi/yf/radare2/row-validation-output/case-007/runs/20260603T170026Z.stderr.txt
  - /home/kery-qi/yf/radare2/row-validation-output/case-007/runs/20260603T170054Z.stderr.txt
- Run JSON:
  - /home/kery-qi/yf/radare2/row-validation-output/case-007/runs/20260603T170026Z.run.json
  - /home/kery-qi/yf/radare2/row-validation-output/case-007/runs/20260603T170054Z.run.json
- Exit code: 0 for both confirming runs because UBSan was configured to continue after diagnostics.
- Sanitizer kind: UBSan
- Relevant excerpt: `../libr/core/cmd_anal.inc.c:9627:26: runtime error: left shift of 1342177280 by 1 places cannot be represented in type 'int'`
- Relevant stack/source frames:
  - `cmd_anal_opcode_bits` at `libr/core/cmd_anal.inc.c:9627:26`
  - `cmd_anal_opcode` at `libr/core/cmd_anal.inc.c:9927:4`
  - `cmd_anal` at `libr/core/cmd_anal.inc.c:16135:3`
  - `run_commands` at `libr/main/radare2.c:398:3`
- Source link: /home/kery-qi/yf/radare2/libr/core/cmd_anal.inc.c

## Reasoning

The crafted x86-64 input is opened by the sanitizer-built `radare2` executable, and `-c aobj` asks the normal command dispatcher to decode bit-level opcode metadata for the current instruction. In `cmd_anal_opcode_bits`, repeated bit classifications update `int numbers[8]` with `numbers[word_change] <<= 1`. For this RIP-relative instruction, enough bit classifications accumulate in the same `numbers` slot to shift `1342177280` left by one, which cannot be represented as a signed `int`. UBSan reports the overflow at the suspected source line with a stack through the executable command path, so the case is confirmed.

## Limitations

The sanitizer build also emits unrelated UBSan function-pointer type diagnostics during normal startup and teardown. They are not used as confirming evidence. The confirming signal is the repeated UBSan left-shift diagnostic at `libr/core/cmd_anal.inc.c:9627:26` in both executable runs.

## Remediation Hint

Avoid signed overflow in the bit accumulator. Use an unsigned type wide enough for the maximum collected bits, or bound the number of shifted bits before updating `numbers[word_change]`.
