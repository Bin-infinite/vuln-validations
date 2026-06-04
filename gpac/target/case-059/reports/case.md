# case-059 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan detected member access within a null `GF_XMLNode` in `gf_xml_parse_bit_sequence_bs`.
- Reason: the minimal harness calls the exported parser entrypoint with `bsroot == NULL` and a valid output bitstream; both captured runs stop at `src/utils/xml_bin_custom.c:556:53`.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc (sanitized build artifact root)
- Confirming library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Binary SHA-256: 37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84 for `libgpac.so.16.16.0`
- Sanitizer family: ASan+UBSan; build config includes `-fsanitize=address,undefined`

## Validation Mode

- Mode: library-harness
- Mode reason: `gf_xml_parse_bit_sequence_bs` is exported from `libgpac` and documented in `include/gpac/xml.h` as an SDK bit-sequence parser API. The provided sanitizer path is a GPAC sanitizer build directory containing the sanitized shared library used for validation.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Auxiliary harness used: no; the harness is the confirming library-level PoC.

## Harness Details

- Harness used: yes
- Harness necessity: the case targets an exported library parser function rather than a single required CLI-only input surface, so a minimal library harness is appropriate to validate the public API behavior directly.
- Related library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library API/entrypoint: `GF_Err gf_xml_parse_bit_sequence_bs(GF_XMLNode *bsroot, const char *parent_url, const char *base_media, GF_BitStream *bs)`
- Harness design rationale: the harness allocates a valid dynamic write `GF_BitStream` with `gf_bs_new`, passes `NULL` only for `bsroot`, and calls the target entrypoint once. This isolates the suspected null-root dereference from unrelated parser setup.
- Harness evidence role: confirming evidence for the library-harness validation mode.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-059
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-059/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-059/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-059/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-059/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-059/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-059/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac source checkout and /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc sanitizer build

## Case

- ID: case-059
- File: src/utils/xml_bin_custom.c
- Function: gf_xml_parse_bit_sequence_bs
- Type: Null Pointer Dereference
- Notes: CSV row did not provide additional notes.

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-059/pocs/null_bsroot_harness.c; /home/kery-qi/yf/gpac/row-validation-output/case-059/pocs/run_null_bsroot.sh; /home/kery-qi/yf/gpac/row-validation-output/case-059/build/null_bsroot_harness
- Harness source SHA-256: d3833530670d2a4cd3bd7a5a66a287a742343d61a3dbb69a5c888e445f8e437e
- Harness binary SHA-256: 36b58f0446696ac31728ea929741fba51ff54e68ef99e36cc14083d020eb0d37
- Compile command: `clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -DGPAC_HAVE_CONFIG_H -DASAN_ENABLED -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc /home/kery-qi/yf/gpac/row-validation-output/case-059/pocs/null_bsroot_harness.c -lgpac -o /home/kery-qi/yf/gpac/row-validation-output/case-059/build/null_bsroot_harness`
- Command: `/home/kery-qi/yf/gpac/row-validation-output/case-059/pocs/run_null_bsroot.sh`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-059
- Environment: sanitizer defaults captured in run JSON; the run script prepends /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc to `LD_LIBRARY_PATH`
- Timeout: 10 seconds per run

## Evidence

- Run logs: /home/kery-qi/yf/gpac/row-validation-output/case-059/runs/20260603T104010Z.run.json and /home/kery-qi/yf/gpac/row-validation-output/case-059/runs/20260603T104028Z.run.json
- Exit code: -6 for both runs
- Sanitizer kind: UBSan
- Relevant excerpt: `runtime error: member access within null pointer of type 'GF_XMLNode'`
- Relevant stack/source frames:
  - `gf_xml_parse_bit_sequence_bs` at /home/kery-qi/yf/gpac/src/utils/xml_bin_custom.c:556:53
  - `main` at /home/kery-qi/yf/gpac/row-validation-output/case-059/pocs/null_bsroot_harness.c:18:13
- Source link to suspected code: /home/kery-qi/yf/gpac/src/utils/xml_bin_custom.c:556 dereferences `bsroot->content` in the first loop condition before checking `bsroot`.

## Reasoning

The target function starts iterating with `gf_list_enum(bsroot->content, &i)` and has no prior null check for `bsroot`. The PoC keeps `bs_orig` valid, so the observed undefined behavior is specifically tied to the null `bsroot` argument. UBSan reports the null member access in the suspected function and file on two independent captured runs, satisfying the sanitizer evidence requirement for this library API case.

## Limitations

This validation confirms the exported library API behavior with a null `bsroot`; it does not show a separate malformed XML/NHML file that makes the GPAC CLI pass a null root into the function. No alternate null argument combinations were tested.

## Remediation Hint

Add parameter validation at the start of `gf_xml_parse_bit_sequence_bs`, returning an error such as `GF_BAD_PARAM` when `bsroot` or `bs_orig` is null before dereferencing either pointer. The wrapper `gf_xml_parse_bit_sequence` should also propagate the parser error instead of unconditionally returning `GF_OK`.
