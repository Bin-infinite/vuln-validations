# case-017 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan detected a store through a null `GF_ESD **` in `GetESD`.
- Reason: The PoC calls `GetESD(&moov, 1, 1, NULL)` with a non-null minimal `GF_MovieBox`; UBSan reports the null pointer store at `src/isomedia/track.c:81` before any later media parsing logic runs.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Sanitizer binary path provided: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary path note: the provided path is a sanitizer build output directory, not a single regular executable.
- Concrete sanitizer artifact used: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a
- Concrete artifact SHA-256: f3fe80afdef10e730f83b73aa31f1873a10d352abc0aff3bd0b6e51f7c5b0361
- Related shared library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related shared library SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84
- Harness binary: /home/kery-qi/yf/gpac/row-validation-output/case-017/build/getesd_null_out_harness
- Harness binary SHA-256: 996a84a74135d1994d37bb208db80cb4a2bf85d671851db3bf6954107f5364a2
- Sanitizer family: UBSan with ASan also enabled in the build flags

## Validation Mode

- Mode: library-harness
- Mode reason: `GetESD` is internal ISO media library code compiled into `libgpac`; the row names this internal function rather than an executable-only command path. The sanitizer build also provides `libgpac_static.a`, and the public API `gf_isom_get_esd` confirms this code belongs to the GPAC library surface.
- Confirming target: a local harness linked against `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a`.
- Auxiliary harness used: no separate auxiliary harness was used; the harness is the confirming library PoC.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-017
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-017/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-017/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-017/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-017/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-017/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-017/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a and /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0

## Case

- ID: case-017
- File: src/isomedia/track.c
- Function: GetESD
- Type: Null Pointer Dereference
- Notes: CSV row only provided file, function, id, and vulnerability type.

## PoC

- Harness source: /home/kery-qi/yf/gpac/row-validation-output/case-017/pocs/getesd_null_out_harness.c
- Harness source SHA-256: ef59e61e3a9eab622495d038d7f19c13e1095613546e6532e6cdcf0a56874618
- Runner script: /home/kery-qi/yf/gpac/row-validation-output/case-017/pocs/run_getesd_null_out.sh
- Runner script SHA-256: e08bc88917d6a5234e5d243d1482be419b30c975f36707f070ccbf458d92be30
- Generated inputs: none; the defect is reached by passing a null output pointer to the library function.
- Command: `bash /home/kery-qi/yf/gpac/row-validation-output/case-017/pocs/run_getesd_null_out.sh`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-017
- Timeout: 20 seconds
- Environment: captured by each run JSON; `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `LSAN_OPTIONS=detect_leaks=0`, `MSAN_OPTIONS=halt_on_error=1:symbolize=1`, `TSAN_OPTIONS=halt_on_error=1`.
- Build command summary: the runner invokes `clang` with GPAC sanitizer build includes, `-fsanitize=address,undefined`, and links `-lgpac_static` from `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`.

## Evidence

- Run count: 2
- Run 1 JSON: /home/kery-qi/yf/gpac/row-validation-output/case-017/runs/20260603T033543Z.run.json
- Run 1 stderr: /home/kery-qi/yf/gpac/row-validation-output/case-017/runs/20260603T033543Z.stderr.txt
- Run 1 exit code: 134
- Run 1 sanitizer kind: UBSan
- Run 2 JSON: /home/kery-qi/yf/gpac/row-validation-output/case-017/runs/20260603T033555Z.run.json
- Run 2 stderr: /home/kery-qi/yf/gpac/row-validation-output/case-017/runs/20260603T033555Z.stderr.txt
- Run 2 exit code: 134
- Run 2 sanitizer kind: UBSan
- Relevant excerpt: `/home/kery-qi/yf/gpac/src/isomedia/track.c:81:2: runtime error: store to null pointer of type 'GF_ESD *'`
- Relevant stack/source frames:
  - `GetESD` at `/home/kery-qi/yf/gpac/src/isomedia/track.c:81:10`
  - `main` at `/home/kery-qi/yf/gpac/row-validation-output/case-017/pocs/getesd_null_out_harness.c:16:9`
- Source link: `/home/kery-qi/yf/gpac/src/isomedia/track.c:81` is `*outESD = NULL;`, and the only preceding guard in the function checks `moov`, not `outESD`.

## Reasoning

The null pointer dereference hypothesis is confirmed. `GetESD` accepts an output parameter `GF_ESD **outESD`, checks only `moov`, computes the track number, sets `dpnd`, and then immediately executes `*outESD = NULL`. The PoC supplies a valid non-null `GF_MovieBox` with an initialized `trackList`, and passes `NULL` for `outESD`. Both captured runs produce the same UBSan diagnostic at the suspected function and source line. The diagnostic occurs before `gf_isom_get_track`, `Media_GetESD`, or any media file parsing, so it is directly tied to the row's file/function rather than an unrelated parser condition.

## Limitations

The confirming PoC validates the library function contract directly and does not prove that a stock command-line invocation of `MP4Box` or `gpac` passes a null `outESD` to `GetESD`. That is acceptable for this case because the selected validation mode is `library-harness`, the vulnerable code is part of `libgpac`, and the sanitizer evidence comes from code linked from the sanitizer-built GPAC library artifact.

## Remediation Hint

Add an early `outESD` null check in `GetESD` before `*outESD = NULL`, returning an appropriate invalid-argument or invalid-file error. Keep the existing `moov` guard and avoid writing to caller-provided output storage until the pointer itself has been validated.
