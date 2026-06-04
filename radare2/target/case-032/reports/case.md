# case-032 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-use-after-free
- Reason: Running the sanitizer-built `radare2` executable with `cmd.load=o-.` closes the current IO descriptor while `r_core_bin_load` is still using its cached `desc` pointer. ASan reports a read from freed memory at `libr/core/cfile.c:782` in `r_core_bin_load`.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary path provided by orchestrator: /home/kery-qi/yf/radare2/build
- Confirming executable: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Confirming executable SHA-256: ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8
- Related library: /home/kery-qi/yf/radare2/build/libr/core/libr_core.so.6.0.0
- Related library SHA-256: f60115f1b7d171470f8dc32e6da095dab84657a1892881e3678cc3dfc4ab7145
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer instrumentation present; ASan is the confirming sanitizer.

## Validation Mode

- Mode: executable-poc
- Mode reason: `r_core_bin_load` is a `libr_core` API, but the sanitizer build includes the real `radare2` CLI that calls this function during normal file loading. Confirmation therefore uses the sanitizer-built executable and CLI-controlled inputs instead of a custom harness.
- Confirming target: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Auxiliary harness used: No

## Harness Details

- Harness used: No
- Harness necessity: No harness was needed because the shipped CLI reaches `r_core_bin_load`.
- Related library: libr_core, /home/kery-qi/yf/radare2/build/libr/core/libr_core.so.6.0.0
- Related library API/entrypoint: `r_core_bin_load(RCore *r, const char *filenameuri, ut64 baddr)`
- Harness design rationale: Not applicable; the PoC is an executable-level CLI run.
- Harness evidence role: None; all confirming evidence comes from the sanitizer-built executable.

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-032
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-032/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-032/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-032/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-032/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-032/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-032/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/radare2/build

## Case

- ID: case-032
- File: libr/core/cfile.c
- Function: r_core_bin_load
- Type: Use After Free
- Notes: CSV row 32 provided no extra notes.

## PoC

- Files: /home/kery-qi/yf/radare2/row-validation-output/case-032/pocs/run_cmdload_close_cli.sh
- Input: /home/kery-qi/yf/radare2/row-validation-output/case-032/inputs/probe.elf
- Input SHA-256: ec61b2d284e869fb3ccb64a08bcd98e673d5d6229db97bc66e2fcfa2f68902a9
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/radare2/row-validation-output/case-032 --cwd /home/kery-qi/yf/radare2 --timeout 20 -- bash /home/kery-qi/yf/radare2/row-validation-output/case-032/pocs/run_cmdload_close_cli.sh`
- Script payload: `/home/kery-qi/yf/radare2/build/binr/radare2/radare2 -q -e scr.color=0 -e cmd.load=o-. -c q /home/kery-qi/yf/radare2/row-validation-output/case-032/inputs/probe.elf`
- Working directory: /home/kery-qi/yf/radare2
- Environment: `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=0`, `LSAN_OPTIONS=detect_leaks=0`
- Timeout: 20 seconds

## Evidence

- Confirming run logs:
  - /home/kery-qi/yf/radare2/row-validation-output/case-032/runs/20260603T173309Z.stderr.txt
  - /home/kery-qi/yf/radare2/row-validation-output/case-032/runs/20260603T173332Z.stderr.txt
- Confirming run JSON:
  - /home/kery-qi/yf/radare2/row-validation-output/case-032/runs/20260603T173309Z.run.json
  - /home/kery-qi/yf/radare2/row-validation-output/case-032/runs/20260603T173332Z.run.json
- Exit code: -6 on both confirming runs
- Sanitizer kind: AddressSanitizer
- Relevant excerpt: `ERROR: AddressSanitizer: heap-use-after-free`, `READ of size 4`, `r_core_bin_load /home/kery-qi/yf/radare2/build/../libr/core/cfile.c:782:14`
- Top relevant stack frames:
  - Read after free: `r_core_bin_load`, `libr/core/cfile.c:782`
  - Caller: `binload`, `libr/main/radare2.c:575`
  - CLI entry: `r_main_radare2`, `libr/main/radare2.c:1541`
  - Free site: `r_io_desc_del`, `libr/io/io_desc.c:61`; `r_io_desc_close`, `libr/io/io_desc.c:178`; `cmd_open`, `libr/core/cmd_open.inc.c:2574`
  - Free trigger inside same load: `r_core_cmd`, `libr/core/cmd.c:6469`; `r_core_bin_load`, `libr/core/cfile.c:735`
- Source linkage: `cmd.load` is executed at `libr/core/cfile.c:733-735`; after `o-.` closes the descriptor, the same function later reads `desc->perm` at `libr/core/cfile.c:782`.
- Auxiliary non-confirming probe: /home/kery-qi/yf/radare2/row-validation-output/case-032/pocs/run_dbginfo_cli.sh exercised the `.dSYM` companion path twice and produced only unrelated UBSan function-pointer-type diagnostics, not a UAF.

## Reasoning

The confirming PoC uses the actual sanitizer-built `radare2` executable. The CLI option `-e cmd.load=o-.` sets a load-time command. During `r_core_bin_load`, line 735 runs that command, and `o-.` closes the current file descriptor through `cmd_open` and `r_io_desc_close`. ASan then reports that `r_core_bin_load` continues and reads from the freed `RIODesc` at line 782. The faulting frame, the free stack, and the same-function command hook tie the sanitizer report directly to the suspected function and vulnerability type. The result was reproduced in two independent captured runs.

## Limitations

The build emits unrelated UBSan function-pointer-type diagnostics during startup, so UBSan was made non-fatal in the PoC script to allow ASan UAF detection to proceed. Leak detection was disabled to avoid unrelated shutdown leaks. These settings do not suppress the confirming ASan heap-use-after-free.

## Remediation Hint

Avoid retaining and reusing `desc`, `plugin`, and `binfile` across execution of `cmd.load`, because that command can mutate or close the active IO/bin state. Re-fetch and validate the current descriptor and binfile after `r_core_cmd`, or forbid state-destructive commands during this phase.
