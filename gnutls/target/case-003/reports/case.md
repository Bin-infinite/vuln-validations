# case-003 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan null read / SEGV in two confirming runs
- Reason: A minimal harness calls the public `gnutls_hmac_fast()` API with `ptext == NULL` and `ptext_len == 1`; the ASan stack reaches `wrap_nettle_mac_fast` at `lib/nettle/mac.c:446`, where the unchecked null `text` pointer is passed into `nettle_sha256_update`.

## Target

- Repository: /home/kery-qi/yf/gnutls
- Commit: e21700cebd9f02c89b760fbc4001761c686b490a
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gnutls/build/src
- Binary SHA-256: directory input has no single hash; validating library `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5` SHA-256 `58e53bfb0ca0eb7528bed38e3b33e22ff6c7e3b0752fb9e69db6068ca463a594`
- Sanitizer family: ASan and UBSan instrumentation present; confirming evidence is ASan

## Validation Mode

- Mode: library-harness
- Mode reason: `wrap_nettle_mac_fast` is a static backend function in `libgnutls`, exported to callers through the public `gnutls_hmac_fast()` API rather than as code owned by a single command-line executable.
- Confirming target: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`
- Auxiliary harness used: no; the harness is the confirming library validation artifact

## Harness Details

- Harness used: yes
- Harness necessity: The suspected function is internal library code and is not directly invokable through the provided `build/src` command directory; a library harness is the smallest stable way to reach it through the supported public API.
- Related library: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`
- Related library API/entrypoint: `gnutls_hmac_fast(GNUTLS_MAC_SHA256, key, 16, NULL, 1, digest)`
- Harness design rationale: The harness initializes GnuTLS, supplies a valid 16-byte key and digest buffer, disables CPU crypto acceleration with `GNUTLS_CPUID_OVERRIDE=0x1`, and passes a null text pointer with nonzero length so execution reaches the plain Nettle backend path under test.
- Harness evidence role: confirming evidence

## Workspace

- Output directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003
- Workspace directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003/workspace
- Build directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003/build
- PoC directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003/pocs
- Input directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003/inputs
- Run directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003/runs
- Artifact directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003/artifacts
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/gnutls`; sanitized build tree `/home/kery-qi/yf/gnutls/build`

## Case

- ID: case-003
- File: lib/nettle/mac.c
- Function: wrap_nettle_mac_fast
- Type: Null Pointer Dereference
- Notes: CSV row provided no additional notes

## PoC

- Files: `/home/kery-qi/yf/gnutls/row-validation-output/case-003/pocs/hmac_null_text.c` SHA-256 `c5ed97d014ccac4ae8121a014cdf4331ff167a1eea21d6e3afabf1ae626c7d92`; `/home/kery-qi/yf/gnutls/row-validation-output/case-003/pocs/run_hmac_null_text.sh` SHA-256 `95ec3a9221a4da515fba3953b204cf440735b7fb7a9ed50cc5771139f1e9519b`; built harness `/home/kery-qi/yf/gnutls/row-validation-output/case-003/build/hmac_null_text` SHA-256 `bef43cfe34e48c0a8535116a9ffa55a9ecb6642cd48e707b962becc65af8c778`
- Build command: `gcc -fsanitize=address,undefined -g -O0 -I/home/kery-qi/yf/gnutls/lib/includes -I/home/kery-qi/yf/gnutls/build/lib/includes /home/kery-qi/yf/gnutls/row-validation-output/case-003/pocs/hmac_null_text.c -L/home/kery-qi/yf/gnutls/build/lib/.libs -Wl,-rpath,/home/kery-qi/yf/gnutls/build/lib/.libs -lgnutls -o /home/kery-qi/yf/gnutls/row-validation-output/case-003/build/hmac_null_text`
- Command: `python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run --out /home/kery-qi/yf/gnutls/row-validation-output/case-003 --cwd /home/kery-qi/yf/gnutls/row-validation-output/case-003 --timeout 10 -- /home/kery-qi/yf/gnutls/row-validation-output/case-003/pocs/run_hmac_null_text.sh`
- Working directory: /home/kery-qi/yf/gnutls/row-validation-output/case-003
- Environment: validator-provided `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1`, `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`, `LSAN_OPTIONS=detect_leaks=0`, `MSAN_OPTIONS=halt_on_error=1:symbolize=1`, `TSAN_OPTIONS=halt_on_error=1`; runner-provided `GNUTLS_CPUID_OVERRIDE=0x1`
- Timeout: 10 seconds

## Evidence

- Run log: `/home/kery-qi/yf/gnutls/row-validation-output/case-003/runs/20260603T113619Z.stderr.txt`
- Exit code: -6
- Sanitizer kind: ASan
- Relevant excerpt: `AddressSanitizer: SEGV on unknown address 0x000000000000`; `The signal is caused by a READ memory access`; `Hint: address points to the zero page`.
- Relevant stack/source frames: `#0 nettle_sha256_update`; `#1 wrap_nettle_mac_fast /home/kery-qi/yf/gnutls/build/lib/nettle/../../../lib/nettle/mac.c:446`; `#2 _gnutls_mac_fast /home/kery-qi/yf/gnutls/build/lib/../../lib/hash_int.c:178`; `#3 gnutls_hmac_fast /home/kery-qi/yf/gnutls/build/lib/../../lib/crypto-api.c:801`; `#4 main /home/kery-qi/yf/gnutls/row-validation-output/case-003/pocs/hmac_null_text.c:22`
- Reproduction check: `/home/kery-qi/yf/gnutls/row-validation-output/case-003/runs/20260603T113636Z.stderr.txt` reports the same ASan zero-page read with `wrap_nettle_mac_fast` at `lib/nettle/mac.c:446` and exit code `-6`.
- Exploratory run note: `/home/kery-qi/yf/gnutls/row-validation-output/case-003/runs/20260603T113529Z.stderr.txt` hit an unrelated UBSan function-pointer diagnostic in the accelerated x86 HMAC path; it is not used as confirming evidence.

## Reasoning

The vulnerability hypothesis is validated. In `wrap_nettle_mac_fast`, line 446 calls `ctx.update(&ctx, text_size, text)` after initializing the MAC context and setting the key. There is no guard rejecting `text == NULL` when `text_size > 0`. The harness reaches this path through the documented public API `gnutls_hmac_fast`, and the ASan report shows the null pointer being dereferenced in the immediate callee `nettle_sha256_update` with `wrap_nettle_mac_fast` as the direct caller. The issue is reproducible in two captured ASan runs.

## Limitations

The test covers the SHA256 HMAC fast path with CPU acceleration disabled to select the requested Nettle backend. It does not enumerate every MAC algorithm or every higher-level application workflow. The provided sanitizer binary path is a directory of command executables, so the report hashes the sanitized `libgnutls.so` that contains the validated code.

## Remediation Hint

Reject null `text` input with nonzero `text_size` before `ctx.update`, returning a negative GnuTLS error such as `GNUTLS_E_INVALID_REQUEST`; audit related MAC and digest fast paths for the same null-buffer contract.
