# case-004 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan SEGV on a null read, with the stack passing through `wrap_x86_hmac_fast` in `lib/accelerated/x86/hmac-x86-ssse3.c`.
- Reason: A public `gnutls_hmac_fast()` call with `key == NULL` and `keylen == 16` reaches the x86 SSSE3 accelerated HMAC provider and dereferences the null key during `ctx.setkey(&ctx, key_size, key)`.

## Target

- Repository: `/home/kery-qi/yf/gnutls`
- Commit: `e21700cebd9f02c89b760fbc4001761c686b490a`
- Worktree dirty at init: `true` (untracked `gnutls.csv` and `row-validation-output/`)
- User-provided sanitizer binary path: `/home/kery-qi/yf/gnutls/build/src` (directory of built executables)
- Confirming library binary: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`
- Confirming library SHA-256: `58e53bfb0ca0eb7528bed38e3b33e22ff6c7e3b0752fb9e69db6068ca463a594`
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer (`-fsanitize=address,undefined`)

## Validation Mode

- Mode: library-harness
- Mode reason: The suspected function is a `static` accelerated MAC implementation inside `libgnutls`, registered as a provider for the exported library API. The supplied `/home/kery-qi/yf/gnutls/build/src` path is a directory containing CLI tools, but the vulnerable code is in the shared library.
- Confirming target: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`, reached through the public `gnutls_hmac_fast()` API.
- Auxiliary harness used: yes

## Harness Details

- Harness used: yes
- Harness necessity: This is library code with a static internal function, so a minimal linked harness is needed to call the public API and let GnuTLS select the registered accelerated provider.
- Related library: `libgnutls` at `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`
- Related library API/entrypoint: `gnutls_hmac_fast(GNUTLS_MAC_SHA1, key, keylen, ptext, ptext_len, digest)`
- Harness design rationale: The harness calls `gnutls_global_init()`, then invokes `gnutls_hmac_fast()` with `GNUTLS_CPUID_OVERRIDE=0x4` to force SSSE3 provider registration and passes `NULL` as the key with a nonzero key length. Other buffers are valid so the sanitizer report isolates the null-key path.
- Harness evidence role: Confirming evidence

## Workspace

- Output directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004`
- Workspace directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/workspace`
- Build directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/build`
- PoC directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/pocs`
- Input directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/inputs`
- Run directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/runs`
- Artifact directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/artifacts`
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/gnutls`; sanitized in-tree library `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`

## Case

- ID: `case-004`
- File: `lib/accelerated/x86/hmac-x86-ssse3.c`
- Function: `wrap_x86_hmac_fast`
- Type: `Null Pointer Dereference`
- Notes: CSV row 4 supplied no additional notes.

## PoC

- Files: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/pocs/hmac_null_poc.c`, `/home/kery-qi/yf/gnutls/row-validation-output/case-004/pocs/run_hmac_null.sh`
- Harness SHA-256: `b9d114765a21b9c995991fccca23ac1e03d220cd2b05bbe8eb3ce1d5d3ac4ee1`
- Run script SHA-256: `30cae164a01ff7cbe26333299f9a83f8a7055f51b348f6f8c8aac53a6fa76c40`
- Harness binary: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/build/hmac_null_poc`
- Harness binary SHA-256: `7d268a5a966051cc334a1fff7ef08730d9ee006ea3d45a48a6339aa461e17c90`
- Compile command: `clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -I/home/kery-qi/yf/gnutls/lib/includes -I/home/kery-qi/yf/gnutls/build/lib/includes /home/kery-qi/yf/gnutls/row-validation-output/case-004/pocs/hmac_null_poc.c -L/home/kery-qi/yf/gnutls/build/lib/.libs -Wl,-rpath,/home/kery-qi/yf/gnutls/build/lib/.libs -lgnutls -o /home/kery-qi/yf/gnutls/row-validation-output/case-004/build/hmac_null_poc`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gnutls/row-validation-output/case-004 --cwd /home/kery-qi/yf/gnutls/row-validation-output/case-004 --timeout 10 -- bash -lc 'GNUTLS_CPUID_OVERRIDE=0x4 UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 ASAN_OPTIONS=halt_on_error=1:abort_on_error=0:symbolize=1:detect_leaks=0 /home/kery-qi/yf/gnutls/row-validation-output/case-004/build/hmac_null_poc key-null'`
- Working directory: `/home/kery-qi/yf/gnutls/row-validation-output/case-004`
- Environment: `GNUTLS_CPUID_OVERRIDE=0x4`, `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`, `ASAN_OPTIONS=halt_on_error=1:abort_on_error=0:symbolize=1:detect_leaks=0`
- Timeout: 10 seconds

## Evidence

- Run log 1: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/runs/20260603T113706Z.stderr.txt`
- Run log 2: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/runs/20260603T113801Z.stderr.txt`
- Exit code: `1` for both confirming runs
- Sanitizer kind: ASan and UBSan
- Relevant excerpt: `ERROR: AddressSanitizer: SEGV on unknown address 0x000000000000`; `The signal is caused by a READ memory access`; `Hint: address points to the zero page.`
- Relevant stack/source frames:
  - `_nettle_memxor_sse2` at `/usr/src/nettle-3.9.1-2.2build1.1/memxor-2.s:171`
  - `wrap_x86_hmac_fast` at `/home/kery-qi/yf/gnutls/lib/accelerated/x86/hmac-x86-ssse3.c:297`
  - `_gnutls_mac_fast` at `/home/kery-qi/yf/gnutls/lib/hash_int.c:167`
  - `gnutls_hmac_fast` at `/home/kery-qi/yf/gnutls/lib/crypto-api.c:801`
  - `main` in `/home/kery-qi/yf/gnutls/row-validation-output/case-004/pocs/hmac_null_poc.c`
- Additional path evidence: UBSan reports the accelerated callback call at `hmac-x86-ssse3.c:297`, confirming that `GNUTLS_CPUID_OVERRIDE=0x4` selected the x86 SSSE3 HMAC backend.

## Reasoning

`wrap_x86_hmac_fast()` initializes an on-stack `struct x86_hmac_ctx`, then calls `ctx.setkey(&ctx, key_size, key)` without validating `key` when `key_size` is nonzero. Through the public API, `_gnutls_mac_fast()` dispatches to the registered provider's `.fast` callback. With SSSE3 forced, the provider is `_gnutls_hmac_sha_x86_ssse3`, and the null `key` is passed into the HMAC set-key operation. ASan then reports a read from address zero during Nettle's memxor routine, with `wrap_x86_hmac_fast` on the stack at the exact call site. The run was reproduced twice with the same sanitizer classification and exit code, so the null pointer dereference hypothesis is confirmed for this backend.

## Limitations

The confirming PoC uses `GNUTLS_CPUID_OVERRIDE=0x4` to force the accelerated SSSE3 provider; without that environment, the host's default provider selection may differ. The PoC demonstrates null `key` with nonzero `key_size`; it does not separately validate null `text` or null `digest`, although the same function also forwards those pointers without local checks.

## Remediation Hint

Validate pointer arguments before calling the backend callbacks in the public MAC fast path or in `wrap_x86_hmac_fast()`. At minimum, reject `key == NULL && key_size > 0`, `text == NULL && text_size > 0`, and `digest == NULL` with a negative GnuTLS error before invoking `ctx.setkey`, `ctx.update`, or `ctx.digest`.
