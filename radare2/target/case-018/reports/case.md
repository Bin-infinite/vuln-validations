# case-018 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-use-after-free reproduced twice with the sanitizer-built `radare2` executable.
- Reason: The `pde` command reaches `r_core_disasm_pde`; an `ahb 16 @ 0x5` bitness hint makes `r_core_seek_arch_bits()` reset the analysis register profile inside the pde loop, and the next loop iteration reads the previously freed `PC` register item.

## Target

- Repository: /home/kery-qi/yf/radare2
- Commit: a2bb4f058c410f9ef988f9ce13b37303b9d739e8
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Binary SHA-256: ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8
- Shared core library: /home/kery-qi/yf/radare2/build/libr/core/libr_core.so.6.0.0
- Shared core library SHA-256: f60115f1b7d171470f8dc32e6da095dab84657a1892881e3678cc3dfc4ab7145
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer (`b_sanitize=address,undefined` in Meson build options)

## Validation Mode

- Mode: executable-poc
- Mode reason: `r_core_disasm_pde` is compiled into `libr_core` and is invoked by the user-facing `pde` print command in the provided sanitizer-built `radare2` executable.
- Confirming target: /home/kery-qi/yf/radare2/build/binr/radare2/radare2
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: No harness was needed because the vulnerable function is reachable through `radare2 -i <script> malloc://256`.
- Related library: libr/core/libr_core.so.6.0.0, exercised through the executable.
- Related library API/entrypoint: CLI command `pdeqq 4`, dispatched through `cmd_print` to `r_core_disasm_pde`.
- Harness design rationale: No custom harness was written; the PoC is a radare2 command script.
- Harness evidence role: none

## Workspace

- Output directory: /home/kery-qi/yf/radare2/row-validation-output/case-018
- Workspace directory: /home/kery-qi/yf/radare2/row-validation-output/case-018/workspace
- Build directory: /home/kery-qi/yf/radare2/row-validation-output/case-018/build
- PoC directory: /home/kery-qi/yf/radare2/row-validation-output/case-018/pocs
- Input directory: /home/kery-qi/yf/radare2/row-validation-output/case-018/inputs
- Run directory: /home/kery-qi/yf/radare2/row-validation-output/case-018/runs
- Artifact directory: /home/kery-qi/yf/radare2/row-validation-output/case-018/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/radare2 source tree and /home/kery-qi/yf/radare2/build sanitizer build

## Case

- ID: case-018
- File: libr/core/disasm.c
- Function: r_core_disasm_pde
- Type: Use After Free
- Notes: CSV row 18: `{"file":"libr/core/disasm.c","function":"r_core_disasm_pde","id":"case-018","type":"Use After Free"}`

## PoC

- Files: /home/kery-qi/yf/radare2/row-validation-output/case-018/pocs/pde_bits_uaf.r2 and /home/kery-qi/yf/radare2/row-validation-output/case-018/pocs/run_pde_bits_uaf.sh
- Command: `/home/kery-qi/yf/radare2/row-validation-output/case-018/pocs/run_pde_bits_uaf.sh`
- Working directory: /home/kery-qi/yf/radare2/row-validation-output/case-018
- Environment: runner forces `ASAN_OPTIONS=detect_leaks=0:abort_on_error=1:symbolize=1` and `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=0`; run JSON records the helper's outer sanitizer environment.
- Timeout: 20 seconds
- PoC script summary: starts x86/32 on `malloc://256`, writes `eb0331c09031c0`, sets `ahb 16 @ 0x5`, then runs `pdeqq 4`.

## Evidence

- Run log 1: /home/kery-qi/yf/radare2/row-validation-output/case-018/runs/20260603T171847Z.stderr.txt
- Run log 2: /home/kery-qi/yf/radare2/row-validation-output/case-018/runs/20260603T171915Z.stderr.txt
- Exit code: -6 for both confirming runs
- Sanitizer kind: AddressSanitizer heap-use-after-free
- Relevant excerpt: `READ of size 4` in `r_reg_get_value` called from `r_core_disasm_pde` at `libr/core/disasm.c:8230`; the freed allocation was released through `r_reg_free_internal`, `r_reg_set_profile_string`, `r_anal_set_reg_profile`, `cb_asmbits`, `r_config_set_i`, and `r_core_seek_arch_bits` called from `r_core_disasm_pde` at `libr/core/disasm.c:8305`.
- Relevant stack/source frames:
  - use: `r_reg_get_value` at `libr/reg/rvalue.c:63`, called by `r_core_disasm_pde` at `libr/core/disasm.c:8230`
  - command path: `cmd_print` at `libr/core/cmd_print.inc.c:7355`
  - free: `r_reg_set_profile_string` at `libr/reg/profile.c:170`, `r_anal_set_reg_profile` at `libr/anal/anal.c:245`, `cb_asmbits` at `libr/core/cconfig.c:883`, `r_core_seek_arch_bits` at `libr/core/cio.c:393`, called by `r_core_disasm_pde` at `libr/core/disasm.c:8305`

## Reasoning

The report is confirmed because the PoC runs the sanitizer-built executable itself and the ASan stack links both sides of the UAF to the suspected function. In `r_core_disasm_pde`, `pc` is obtained before the loop and reused at line 8230. After a block-ending jump, line 8305 calls `r_core_seek_arch_bits(core, block_start)`. With the PoC's `ahb 16 @ 0x5` hint, that call changes `asm.bits`; the `asm.bits` callback resets the analysis register profile and frees the old register items. The next loop iteration still uses the stale `pc` register item, producing the ASan heap-use-after-free at line 8230.

The initial captured run `20260603T171812Z` stopped on unrelated UBSan function-pointer diagnostics before reaching the proof path. The two later runs made UBSan non-fatal inside the runner and both produced the same ASan UAF.

## Limitations

The build also emits unrelated UBSan function-pointer diagnostics during startup and command execution; these are not used as confirmation for this case. The PoC is intentionally minimal and uses an in-memory `malloc://256` file with CLI hints rather than a real binary file, but it exercises the same public `pde` executable path.

## Remediation Hint

Refresh register item pointers after `r_core_seek_arch_bits()` changes architecture or bitness, or defer the arch/bits transition until after the loop no longer uses `pc`. Also avoid caching state that can be invalidated by `asm.bits` callbacks across basic-block transitions.
