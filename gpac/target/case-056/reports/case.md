# case-056 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan reported a 32-bit left-shift overflow boundary in `src/bifs/quantize.c`.
- Reason: A library harness calling the sanitizer-built `Q_EncCoordOnUnitSphere` object with `NbBits=33` reproducibly reaches `Q_Quantize(..., NbBits-1, ...)`, where `1 << 32` is evaluated.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Binary SHA-256: not available because the provided binary path is a directory
- Sanitizer family: ASan/UBSan build; UBSan was detected in the confirming runs
- Relevant sanitizer-built library/object hashes:
  - `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`: `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
  - `/home/kery-qi/yf/gpac/build/sanitizer/src/bifs/quantize.o`: `9edb7ad3acb806acd424caa5b479250abd6d86ce91c2f5172bbd7ab8d75aa8e1`

## Validation Mode

- Mode: library-harness
- Mode reason: `Q_EncCoordOnUnitSphere` is BIFS encoder library code in `libgpac`; it is not exported from `libgpac.so`, but it is present in the sanitizer-built `src/bifs/quantize.o` and `libgpac_static.a`.
- Confirming target: sanitizer-built `src/bifs/quantize.o` linked with the sanitizer-built GPAC library for bitstream support.
- Auxiliary harness used: no; the harness is the confirming validation method for this library target.

## Harness Details

- Harness used: yes
- Harness necessity: The suspected function is an internal BIFS quantization routine, not a standalone executable input parser, and the provided target path is a sanitizer build directory rather than a single executable entrypoint for this internal routine.
- Related library: GPAC `libgpac`, specifically `/home/kery-qi/yf/gpac/build/sanitizer/src/bifs/quantize.o` and `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`.
- Related library API/entrypoint: direct internal entrypoint `Q_EncCoordOnUnitSphere(GF_BifsEncoder *, GF_BitStream *, u32, u32, Fixed *)`, using public `gf_bs_new`/`gf_bs_del` bitstream setup.
- Harness design rationale: The harness creates a write bitstream, passes fixed-point unit-sphere coordinates, sets `NbComp=3`, and supplies `NbBits=33` to force the vulnerable `NbBits-1 == 32` path reached from `Q_EncCoordOnUnitSphere` into `Q_Quantize`.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-056
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-056/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-056/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-056/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-056/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-056/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-056/artifacts
- Shared read-only artifacts: sanitizer build under `/home/kery-qi/yf/gpac/build/sanitizer`

## Case

- ID: case-056
- File: src/bifs/quantize.c
- Function: Q_EncCoordOnUnitSphere
- Type: Integer Overflow
- Notes: CSV row 56 supplied no extra notes beyond the file, function, id, and type.

## PoC

- Files:
  - Harness source: `/home/kery-qi/yf/gpac/row-validation-output/case-056/pocs/q_enc_unit_sphere_harness.c`
  - Run script: `/home/kery-qi/yf/gpac/row-validation-output/case-056/pocs/run_harness.sh`
  - Harness binary: `/home/kery-qi/yf/gpac/row-validation-output/case-056/build/q_enc_unit_sphere_harness`
- Harness source SHA-256: `63e0be53ae82f498a872eb82441621d4de3e75fa3d1fd598924f8cca6257184e`
- Run script SHA-256: `46094a2f53d059abecb7f077e735fc2a256fb18a6951ea6c0779859fa8fdcb96`
- Harness binary SHA-256: `391841a29081f03ef08dc451e6ae4442fa5a29c53bb31cb75b5fc341d77a85bc`
- Build command:

```bash
gcc -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer -DGPAC_HAVE_CONFIG_H -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include /home/kery-qi/yf/gpac/row-validation-output/case-056/pocs/q_enc_unit_sphere_harness.c /home/kery-qi/yf/gpac/build/sanitizer/src/bifs/quantize.o /home/kery-qi/yf/gpac/build/sanitizer/src/bifs/unquantize.o -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -lgpac -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -lm -o /home/kery-qi/yf/gpac/row-validation-output/case-056/build/q_enc_unit_sphere_harness
```

- Command:

```bash
/home/kery-qi/yf/gpac/row-validation-output/case-056/pocs/run_harness.sh
```

- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-056`
- Environment: validator-provided `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, and standard sanitizer defaults captured in run JSON
- Timeout: 10 seconds

## Evidence

- Run logs:
  - `/home/kery-qi/yf/gpac/row-validation-output/case-056/runs/20260603T102604Z.run.json`
  - `/home/kery-qi/yf/gpac/row-validation-output/case-056/runs/20260603T102615Z.run.json`
- Exit code: 1 in both runs
- Sanitizer kind: UBSan
- Relevant excerpt:

```text
/home/kery-qi/yf/gpac/src/bifs/quantize.c:147:29: runtime error: shift exponent 32 is too large for 32-bit type 'int'
```

- Relevant stack/source frames:

```text
#0 Q_Quantize /home/kery-qi/yf/gpac/src/bifs/quantize.c:147
#1 Q_EncCoordOnUnitSphere /home/kery-qi/yf/gpac/src/bifs/quantize.c:226
#2 main /home/kery-qi/yf/gpac/row-validation-output/case-056/pocs/q_enc_unit_sphere_harness.c:31
```

## Reasoning

The suspected function computes `Q_Quantize(0, 1, NbBits-1, ...)` at `src/bifs/quantize.c:226`. `Q_Quantize` then evaluates `(1 << NbBits) - 1` at `src/bifs/quantize.c:147`. With the harness input `NbBits=33`, the callee receives `NbBits=32`, causing a left shift of a 32-bit signed `int` by 32. UBSan reports this exact undefined behavior in both captured runs, and the stack includes `Q_EncCoordOnUnitSphere`, so the evidence validates the integer-overflow hypothesis for this case.

## Limitations

The validation uses a library harness rather than a full MP4Box or gpac CLI input because the target routine is an internal BIFS encoder routine and the provided sanitizer target path is a build output directory. This confirms the sanitizer-detectable arithmetic defect in the compiled library object, but it does not prove which external media file or command-line workflow can supply an excessive `NbBits` value.

## Remediation Hint

Validate `NbBits` before using it in shifts in `Q_EncCoordOnUnitSphere` and `Q_Quantize`; reject or clamp values that would make `NbBits-1 >= 31` for signed 32-bit shifts, and use unsigned or wider arithmetic only after enforcing BIFS quantization bounds.
