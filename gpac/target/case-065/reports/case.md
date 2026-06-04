# case-065 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported a null pointer store in `gf_media_get_color_info`.
- Reason: a valid AVC sample description with VUI color fields makes the function write through caller-provided output pointers without null checks; passing `NULL` for `colour_type` reliably triggers UBSan at the suspected source line.

## Target

- Repository: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Worktree dirty at init: true
- Provided sanitizer binary path: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc` (directory containing sanitized GPAC artifacts)
- Confirming artifact: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a`
- Confirming artifact SHA-256: `f3fe80afdef10e730f83b73aa31f1873a10d352abc0aff3bd0b6e51f7c5b0361`
- Related executable artifacts: `MP4Box` SHA-256 `c6a3a2f18c4fffb88753101cb0bf364a2596f7617a0ca8dc4eb23e0856de5a9f`, `gpac` SHA-256 `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- Sanitizer family: ASan and UBSan instrumentation are present; the confirming diagnostic is UBSan.

## Validation Mode

- Mode: library-harness
- Mode reason: `gf_media_get_color_info` is an internal GPAC library function declared in `include/gpac/internal/media_dev.h` and present in the sanitizer-built static library. It is not exported from `libgpac.so`, and normal `MP4Box`/`gpac` call sites pass non-null output pointers, so the hypothesized null pointer contract violation is validated by calling the library entrypoint directly.
- Confirming target: sanitizer-built GPAC static library linked into `/home/kery-qi/yf/gpac/row-validation-output/case-065/build/color_info_null_harness`
- Auxiliary harness used: no separate auxiliary harness; the harness is the confirming evidence for this library API case.

## Harness Details

- Harness used: `/home/kery-qi/yf/gpac/row-validation-output/case-065/pocs/color_info_null_harness.c`
- Run wrapper: `/home/kery-qi/yf/gpac/row-validation-output/case-065/pocs/run-color-info-null.sh`
- Related library: GPAC media/isomedia code in `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a`
- Related library API/entrypoint: `gf_media_get_color_info(GF_ISOFile *, u32, u32, u32 *, u16 *, u16 *, u16 *, Bool *)`
- Harness necessity: the vulnerable condition is a null output pointer supplied by a library caller. The packaged executables do not expose a command-line surface to make their built-in call sites pass null pointers.
- Harness design rationale: the harness initializes GPAC, creates a temporary ISO file object, adds a visual track, installs a minimal AVC configuration containing an SPS with VUI color fields, and then calls `gf_media_get_color_info`. In `ok` mode all output pointers are valid and the function returns color data. In `null-colour-type` mode only `colour_type` is null, isolating the suspected defect.
- Harness evidence role: confirming evidence.
- Harness SHA-256: `65aaa8b4bcdcf15f9e5a279119cba65adad117c77415afa0262d367abcda7718`

## Workspace

- Output directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065`
- Workspace directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065/workspace`
- Build directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065/build`
- PoC directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065/pocs`
- Input directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065/inputs`
- Run directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065/runs`
- Artifact directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065/artifacts`
- Shared read-only artifacts: repository checkout and sanitizer build under `/home/kery-qi/yf/gpac/build/sanitizer`

## Case

- ID: case-065
- File: `src/media_tools/isom_tools.c`
- Function: `gf_media_get_color_info`
- Type: Null Pointer Dereference
- User-provided notes: none

## PoC

- Build command:
  `clang -fsanitize=address,undefined -fno-sanitize-recover -fno-omit-frame-pointer -g -O1 -DGPAC_HAVE_CONFIG_H -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include /home/kery-qi/yf/gpac/row-validation-output/case-065/pocs/color_info_null_harness.c /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a -lm -lGL -lGLU -lX11 -lz -lssl -lcrypto -ljpeg -lpng16 -lpthread -llzma -ldl -o /home/kery-qi/yf/gpac/row-validation-output/case-065/build/color_info_null_harness`
- Control command:
  `/home/kery-qi/yf/gpac/row-validation-output/case-065/pocs/run-color-info-null.sh ok`
- Confirming command:
  `/home/kery-qi/yf/gpac/row-validation-output/case-065/pocs/run-color-info-null.sh null-colour-type`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-065`
- Environment: sanitizer defaults captured by `validate_case.py`; notably `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1` and `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Timeout: 10 seconds

## Evidence

- Runs: 3 total; 1 non-null control run and 2 confirming null-pointer runs
- Control run log: `/home/kery-qi/yf/gpac/row-validation-output/case-065/runs/20260603T110302Z.stderr.txt`
- Confirming run logs: `/home/kery-qi/yf/gpac/row-validation-output/case-065/runs/20260603T110347Z.stderr.txt`, `/home/kery-qi/yf/gpac/row-validation-output/case-065/runs/20260603T110350Z.stderr.txt`
- Control exit code: 0
- Confirming exit code: -6 for both null-pointer runs
- Sanitizer kind: UBSan
- Control excerpt: `ret=0 type=5 prim=1 transfer=1 matrix=1 full=1`
- Sanitizer excerpt: `src/media_tools/isom_tools.c:987:4: runtime error: store to null pointer of type 'u32' (aka 'unsigned int')`
- Relevant stack/source frames:
  - `gf_media_get_color_info` at `/home/kery-qi/yf/gpac/src/media_tools/isom_tools.c:987:17`
  - `main` at `/home/kery-qi/yf/gpac/row-validation-output/case-065/pocs/color_info_null_harness.c:84:13`

## Reasoning

The control run demonstrates that the harness reaches the AVC/VUI branch of `gf_media_get_color_info` and obtains color metadata. The null-pointer run changes only the `colour_type` output argument to `NULL`. UBSan then reports a null store at `src/media_tools/isom_tools.c:987`, the first write through an output pointer in the target function. The finding is therefore tied to the suspected file and function and is reproducible.

## Limitations

The confirmation uses a direct library harness because the vulnerable condition is an invalid library caller contract and the available executables do not expose a way to pass null output pointers into their internal call sites. Existing in-tree call sites inspected in `src/media_tools/isom_tools.c` and `src/filters/mux_isom.c` pass non-null locals, so this report confirms the API-level null pointer dereference rather than an executable CLI-triggerable crash.

## Remediation Hint

Reject null output pointers at function entry, for example by returning `GF_BAD_PARAM` if any required output pointer is null before reading codec configuration or writing color fields.
