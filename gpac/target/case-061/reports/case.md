# case-061 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan null-pointer store in `svg_parse_strokedasharray`.
- Reason: A fault-injected allocation failure for `vals->vals` is not checked before `vals->vals[i] = f->value`, producing a reproducible sanitizer diagnostic at the suspected function.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: directory input; primary library SHA-256 is `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84` for `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer build; confirming evidence is UBSan.

## Validation Mode

- Mode: library-harness
- Mode reason: `svg_parse_strokedasharray` is a `static` helper inside `libgpac` and is reached through the exported library API `gf_svg_parse_attribute`; the provided sanitizer artifact path contains the shared library as well as executables.
- Confirming target: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0` via `/home/kery-qi/yf/gpac/row-validation-output/case-061/build/strokedasharray_harness`
- Auxiliary harness used: no; the harness is the confirming evidence for the library target.

## Harness Details

- Harness used: yes
- Harness necessity: The public executables were explored first, but `MP4Box` SVG import aborts earlier on an unrelated non-recoverable UBSan function-pointer mismatch in `src/filter_core/filter_props.c`; the vulnerable parser is library code, so direct validation through the exported library parser API is appropriate.
- Related library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Related library API/entrypoint: `gf_svg_parse_attribute(NULL, &info, "1", 0)` with `info.fieldType = SVG_StrokeDashArray_datatype` and `info.far_ptr` pointing to an `SVG_StrokeDashArray`.
- Harness design rationale: The harness supplies a minimal stroke dash array value, then a preload shim fails the fourth GPAC allocation after the parser call starts, which corresponds to `vals->vals = gf_malloc(sizeof(Fixed) * vals->count)` in `svg_parse_strokedasharray`.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-061
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-061/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-061/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-061/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-061/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-061/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-061/artifacts
- Shared read-only artifacts: sanitizer build under `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`

## Case

- ID: case-061
- File: src/scenegraph/svg_attributes.c
- Function: svg_parse_strokedasharray
- Type: Null Pointer Dereference
- Notes: CSV row 61 supplied only file, function, id, and type.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-061/pocs/strokedasharray_harness.c`, `/home/kery-qi/yf/gpac/row-validation-output/case-061/pocs/fail_gf_list_new_malloc.c`, `/home/kery-qi/yf/gpac/row-validation-output/case-061/pocs/run_harness.sh`
- Build command: `clang -g -O0 -fsanitize=address,undefined -fno-sanitize-recover -fno-omit-frame-pointer -DGPAC_HAVE_CONFIG_H -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include pocs/strokedasharray_harness.c -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -lgpac -lm -ldl -lpthread -o build/strokedasharray_harness`
- Command: `/home/kery-qi/yf/gpac/row-validation-output/case-061/pocs/run_harness.sh`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-061`
- Environment: captured by run JSON; wrapper also sets `LD_LIBRARY_PATH`, `LD_PRELOAD`, and `CASE061_FAIL_GF_MALLOC_INDEX=4` inside the harness before invoking `gf_svg_parse_attribute`.
- Timeout: 10 seconds.

## Evidence

- Run log: `/home/kery-qi/yf/gpac/row-validation-output/case-061/runs/20260603T104655Z.stderr.txt` and `/home/kery-qi/yf/gpac/row-validation-output/case-061/runs/20260603T104836Z.stderr.txt`
- Exit code: `-6` for both confirming runs.
- Sanitizer kind: UBSan.
- Relevant excerpt: `runtime error: store to null pointer of type 'Fixed' (aka 'float')`
- Relevant stack/source frames: `svg_parse_strokedasharray` at `src/scenegraph/svg_attributes.c:2968:18`; `gf_svg_parse_attribute` at `src/scenegraph/svg_attributes.c:3465:3`; harness `main` at `pocs/strokedasharray_harness.c:23:6`.

## Reasoning

In `svg_parse_strokedasharray`, parsed dash values are first stored in a temporary `GF_List`. The function then assigns `vals->count`, allocates `vals->units` and `vals->vals`, and immediately writes into both arrays. The code checks neither allocation. With a single parsed value and a failed `vals->vals` allocation, `vals->vals` is null while `vals->count` remains one, so the first loop iteration stores through a null `Fixed *`. UBSan reports the null store at the suspected source line and the stack reaches the suspected function through the exported SVG attribute parser.

The earlier executable-level `MP4Box` SVG import attempts did not provide confirming evidence because they abort in unrelated filter initialization code before reaching this bug. They are retained in the run directory as exploratory logs, not as the basis for the verdict.

## Limitations

The PoC uses deterministic allocator fault injection to model `gf_malloc` returning null for the vulnerable allocation. It confirms the null-dereference behavior in the sanitizer-built library path, but it does not show that normal SVG syntax alone can force this allocation failure without memory pressure or allocator failure.

## Remediation Hint

After allocating `vals->units` and `vals->vals`, check both pointers before entering the copy loop. On failure, free the temporary list elements and any partially allocated array, reset `vals->count`, set `*out_e = GF_OUT_OF_MEM`, and return before writing through either array pointer.
