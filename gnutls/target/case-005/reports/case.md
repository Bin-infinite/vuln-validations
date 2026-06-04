# case-005 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan reports a zero-page READ after `gnutls_hash_fast()` is called with a NULL input pointer and nonzero length.
- Reason: The confirming runs reach `wrap_x86_hash_fast` in `lib/accelerated/x86/sha-x86-ssse3.c`, then call `x86_sha256_update` and the SSSE3 SHA-256 block routine with the NULL data pointer, producing a reproducible AddressSanitizer SEGV.

## Target

- Repository: /home/kery-qi/yf/gnutls
- Commit: e21700cebd9f02c89b760fbc4001761c686b490a
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gnutls/build/src
- Binary SHA-256: None; the supplied binary path is a directory. The validated shared library is `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5` with SHA-256 `58e53bfb0ca0eb7528bed38e3b33e22ff6c7e3b0752fb9e69db6068ca463a594`.
- Sanitizer family: ASan and UBSan. The target object `/home/kery-qi/yf/gnutls/build/lib/accelerated/x86/.libs/sha-x86-ssse3.o` imports ASan and UBSan runtime symbols and has SHA-256 `1a2e4b7c50e65c4b37947ee679afcf30738038733d6686c2befdaa1c949e83f0`.

## Validation Mode

- Mode: library-harness
- Mode reason: The suspected function is a static accelerated digest backend inside `libgnutls`, registered as `_gnutls_sha_x86_ssse3.fast`. The provided target path `/home/kery-qi/yf/gnutls/build/src` is a directory of CLI programs and objects, not a single executable with a case-specific input surface. The stable validation route is the public library API that dispatches into this backend.
- Confirming target: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5` through `gnutls_hash_fast`.
- Auxiliary harness used: no; the self-written harness is the confirming artifact for the library target.

## Harness Details

- Harness used: yes
- Harness necessity: A harness is needed because the vulnerable code is a library digest backend and the supplied sanitizer path is not an executable that can be driven directly to this internal backend with a file or command-line input.
- Related library: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5` (`libgnutls`)
- Related library API/entrypoint: Public API `gnutls_hash_fast(GNUTLS_DIG_SHA256, NULL, 64, digest)`, which calls `_gnutls_hash_fast`, then the registered `.fast` backend `wrap_x86_hash_fast`.
- Harness design rationale: The harness initializes GnuTLS, forces the available SSSE3 provider with `GNUTLS_CPUID_OVERRIDE=0x4`, and passes a NULL input pointer with a 64-byte length so the accelerated update path must process one SHA-256 block from address zero.
- Harness evidence role: Confirming evidence. The harness links against the sanitized local `libgnutls` and reaches the suspected source stack in two reproduced captured runs.

## Workspace

- Output directory: /home/kery-qi/yf/gnutls/row-validation-output/case-005
- Workspace directory: /home/kery-qi/yf/gnutls/row-validation-output/case-005/workspace
- Build directory: /home/kery-qi/yf/gnutls/row-validation-output/case-005/build
- PoC directory: /home/kery-qi/yf/gnutls/row-validation-output/case-005/pocs
- Input directory: /home/kery-qi/yf/gnutls/row-validation-output/case-005/inputs
- Run directory: /home/kery-qi/yf/gnutls/row-validation-output/case-005/runs
- Artifact directory: /home/kery-qi/yf/gnutls/row-validation-output/case-005/artifacts
- Shared read-only artifacts: Repository checkout `/home/kery-qi/yf/gnutls`; sanitizer build outputs under `/home/kery-qi/yf/gnutls/build`.

## Case

- ID: case-005
- File: lib/accelerated/x86/sha-x86-ssse3.c
- Function: wrap_x86_hash_fast
- Type: Null Pointer Dereference
- Notes: CSV row 5 only; no extra notes were supplied.

## PoC

- Files: `/home/kery-qi/yf/gnutls/row-validation-output/case-005/pocs/hash_fast_null_harness.c` (SHA-256 `dc0e8372bd6a07bf851da41c0b3111c6ea3c04df75fea5c3280361228ff32bc7`); `/home/kery-qi/yf/gnutls/row-validation-output/case-005/pocs/build_harness.sh` (SHA-256 `93a29860fb5aa1a21604dbc1e040b3519f50f76af950b6ebfbcc67f4ec9b926d`); `/home/kery-qi/yf/gnutls/row-validation-output/case-005/pocs/run_harness.sh` (SHA-256 `95d26645fcbb274b847d1e1b68fcdaaeda917038e32b5a7d27b136c8bcc05e65`); `/home/kery-qi/yf/gnutls/row-validation-output/case-005/build/hash_fast_null_harness` (SHA-256 `5a4b4d34822232ebbe0a493161bf248a5c8b49f0086ef4a66528ff3a6396a345`).
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gnutls/row-validation-output/case-005 --cwd /home/kery-qi/yf/gnutls/row-validation-output/case-005 --timeout 10 -- /home/kery-qi/yf/gnutls/row-validation-output/case-005/pocs/run_harness.sh`
- Working directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-005`
- Environment: Validator default `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`; run script sets `GNUTLS_CPUID_OVERRIDE=0x4`, unsets `LD_LIBRARY_PATH`, and sets `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1` so the ASan null read is observable after the earlier UBSan function-type warning.
- Timeout: 10 seconds

## Evidence

- Run log: exploratory run `/home/kery-qi/yf/gnutls/row-validation-output/case-005/runs/20260603T114253Z.stderr.txt` stopped at a UBSan function-type warning in `wrap_x86_hash_fast`; confirming runs are `/home/kery-qi/yf/gnutls/row-validation-output/case-005/runs/20260603T114352Z.stderr.txt` and `/home/kery-qi/yf/gnutls/row-validation-output/case-005/runs/20260603T114424Z.stderr.txt`.
- Exit code: `-6` for both confirming runs.
- Sanitizer kind: ASan SEGV on address `0x000000000000`, plus a preceding UBSan function-type diagnostic at the same indirect call site.
- Relevant excerpt: `ERROR: AddressSanitizer: SEGV on unknown address 0x000000000000`; `The signal is caused by a READ memory access`; `Hint: address points to the zero page`.
- Relevant stack/source frames: `sha256_block_data_order_ssse3` at `lib/accelerated/x86/elf/sha256-ssse3-x86_64.s:2066`; `x86_sha256_update` at `lib/accelerated/x86/sha-x86-ssse3.c:164`; `wrap_x86_hash_fast` at `lib/accelerated/x86/sha-x86-ssse3.c:352`; `_gnutls_hash_fast` at `lib/hash_int.c:133`; `gnutls_hash_fast` at `lib/crypto-api.c:997`; harness `main` at `pocs/hash_fast_null_harness.c:21`.

## Reasoning

`wrap_x86_hash_fast` initializes a stack `struct x86_hash_ctx`, then unconditionally calls `ctx.update(&ctx, text_size, text)` and `ctx.digest(&ctx, ctx.length, digest)`. For SHA-256 the selected update function is `x86_sha256_update`. With `text == NULL` and `text_size == 64`, the accelerated update path computes one full SHA-256 block and calls the SSSE3 assembly block routine with the NULL data pointer. ASan reports a read from the zero page in that routine, with `wrap_x86_hash_fast` in the stack. The same ASan stack was captured in two consecutive validator runs, so the null pointer dereference hypothesis is confirmed for the library API/backend path.

## Limitations

The harness intentionally drives the library API with invalid caller input. This confirms sanitizer-reachable null dereference behavior in the backend but does not prove that a normal GnuTLS protocol or file parser path can supply a NULL pointer with a nonzero length. The run also exposes an earlier UBSan function-type diagnostic caused by local function pointer casts in the same backend; UBSan was made non-halting in the run script to allow the ASan null dereference evidence to be captured.

## Remediation Hint

Reject `text == NULL && text_size > 0` before dispatching to the digest backend, either in `gnutls_hash_fast`/`_gnutls_hash_fast` or in `wrap_x86_hash_fast`, and add a regression test for NULL input with nonzero length.
