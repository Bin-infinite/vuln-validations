# case-049 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported a null pointer passed to `strcmp` from `gf_sg_script_to_node_field` at `src/scenegraph/vrml_js.c:2985`.
- Reason: `gf_sg_script_to_node_field` stores the result of `JS_ToCString` in `sval` and calls `strcmp(sval, s->buffer)` without checking whether `sval` is `NULL`.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: directory input; executable `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac` SHA-256 `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`, library `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0` SHA-256 `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Sanitizer family: UBSan and ASan instrumentation in the sanitizer build; confirming finding is UBSan.

## Validation Mode

- Mode: library-harness
- Mode reason: The suspected function is scenegraph library code in libgpac. The provided sanitizer path is a build output directory containing both `gpac` and libgpac artifacts; executable attempts with BT/MP4 scene inputs did not independently drive the target conversion path, so the confirmation uses a focused libgpac harness.
- Confirming target: `/home/kery-qi/yf/gpac/row-validation-output/case-049/build/case049_direct_sfstring_harness`
- Auxiliary harness used: yes

## Harness Details

- Harness used: yes
- Harness necessity: The real `gpac` executable accepted crafted scene inputs but did not produce a sanitizer finding linked to `gf_sg_script_to_node_field`; the harness was needed to validate the library conversion routine directly.
- Related library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a` and source file `src/scenegraph/vrml_js.c`
- Related library API/entrypoint: `gf_sg_script_to_node_field(JSContext *, JSValue, GF_FieldInfo *, GF_Node *, GF_JSField *)`
- Harness design rationale: The harness creates a QuickJS context, constructs an `SFString` field whose `buffer` is non-null, passes a failing `JSValue` (`JS_EXCEPTION`) that makes `JS_ToCString` return `NULL`, and calls the target function. This reaches the unchecked `strcmp(sval, s->buffer)` path without unrelated scene loading state.
- Harness evidence role: confirming evidence

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-049
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-049/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-049/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-049/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-049/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-049/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-049/artifacts
- Shared read-only artifacts: repository checkout `/home/kery-qi/yf/gpac`, sanitizer build directory `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`

## Case

- ID: case-049
- File: src/scenegraph/vrml_js.c
- Function: gf_sg_script_to_node_field
- Type: Null Pointer Dereference
- Notes: CSV row 49, no extra notes provided.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-049/pocs/case049_direct_sfstring_harness.c`, `/home/kery-qi/yf/gpac/row-validation-output/case-049/pocs/run_case049_harness.sh`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gpac/row-validation-output/case-049 --cwd /home/kery-qi/yf/gpac --timeout 30 -- /home/kery-qi/yf/gpac/row-validation-output/case-049/pocs/run_case049_harness.sh`
- Working directory: /home/kery-qi/yf/gpac
- Environment: helper sanitizer defaults plus harness-local `UBSAN_OPTIONS=halt_on_error=0:abort_on_error=0:print_stacktrace=1:exitcode=0`
- Timeout: 30 seconds

## Evidence

- Run log: `/home/kery-qi/yf/gpac/row-validation-output/case-049/runs/20260603T115853Z.stderr.txt`
- Exit code: 0 with `UBSAN_OPTIONS=exitcode=0`; sanitizer finding present in log and run JSON.
- Sanitizer kind: UBSan
- Relevant excerpt: `src/scenegraph/vrml_js.c:2985:28: runtime error: null pointer passed as argument 1`
- Relevant stack/source frames: `gf_sg_script_to_node_field` at `src/scenegraph/vrml_js.c:2985`, called by `main` at `pocs/case049_direct_sfstring_harness.c:44`

## Reasoning

The `SFString` branch obtains `sval = JS_ToCString(c, val)` and immediately passes `sval` to `strcmp` when the existing `SFString.buffer` is non-null. The harness sets `target.buffer` to `"seed"` and passes a `JSValue` that causes `JS_ToCString` to fail and return `NULL`. UBSan reports that the null pointer is passed as argument 1 to `strcmp` at the suspected source line. The result reproduced in two captured runs, including `/home/kery-qi/yf/gpac/row-validation-output/case-049/runs/20260603T115841Z.run.json` and `/home/kery-qi/yf/gpac/row-validation-output/case-049/runs/20260603T115853Z.run.json`.

## Limitations

Executable-level attempts using crafted BT and encoded MP4 scene inputs did not independently produce a target sanitizer finding. They either only reached unrelated startup UBSan reports in filter setup or completed without executing the target conversion path. Therefore the verdict is based on a library harness for libgpac, not on a confirming `gpac` executable PoC.

## Remediation Hint

Check every `JS_ToCString` result in `gf_sg_script_to_node_field` before using it. In the `SFString` branch, return or preserve the old field value when `sval == NULL`, and apply the same pattern to `SFURL`, `MFString`, and `MFURL` conversions that pass the result to GPAC string helpers.
