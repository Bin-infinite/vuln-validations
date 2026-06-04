# case-002 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-use-after-free during cleanup of a PKCS7 attribute list, reproducible with `FAIL_AFTER=9`.
- Reason: `gnutls_pkcs7_get_signature_info()` calls `gnutls_pkcs7_add_attr(&info->signed_attrs, ...)` at `lib/x509/pkcs7.c:697`. On the injected allocation failure, `gnutls_pkcs7_add_attr()` frees the existing list at `lib/x509/pkcs7-attrs.c:87` but leaves `info->signed_attrs` pointing to freed memory. The caller then reaches `fail:` and calls `gnutls_pkcs7_signature_info_deinit(info)` at `lib/x509/pkcs7.c:746`, which traverses the freed list and ASan reports heap-use-after-free before a second free can complete.

## Target

- Repository: /home/kery-qi/yf/gnutls
- Commit: e21700cebd9f02c89b760fbc4001761c686b490a
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gnutls/build/src
- Binary SHA-256: None
- Sanitizer family: ASan/UBSan build (`-fsanitize=address,undefined` in `build/config.status`). Confirming evidence is ASan.
- Confirming library artifact: /home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so
- Confirming library SHA-256: 58e53bfb0ca0eb7528bed38e3b33e22ff6c7e3b0752fb9e69db6068ca463a594

## Validation Mode

- Mode: library-harness
- Mode reason: `gnutls_pkcs7_get_signature_info` is an exported `libgnutls` API declared in `lib/includes/gnutls/pkcs7.h` and exported in `lib/libgnutls.map`; it is also called by `src/certtool.c` and tests, but the row targets the library API itself.
- Confirming target: sanitizer-built `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so`, linked by the case harness.
- Auxiliary harness used: no; the harness is the confirming validation mode for this library case.

## Harness Details

- Harness used: /home/kery-qi/yf/gnutls/row-validation-output/case-002/pocs/pkcs7_siginfo_fail_harness.c
- Harness binary: /home/kery-qi/yf/gnutls/row-validation-output/case-002/build/pkcs7_siginfo_fail_harness
- Harness binary SHA-256: ba9a9a1b7c55621bb94f78fa49327ee991032c2bc0331488a4a5264de08b0f96
- Harness necessity: the defect is in an exported library API and requires a deterministic allocation failure after PKCS7 signed attributes have already been appended. A small harness can drive the public API and set GnuTLS' exported allocation function pointers without editing the repository.
- Related library: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so`
- Related library API/entrypoint: `gnutls_pkcs7_get_signature_info(gnutls_pkcs7_t, unsigned, gnutls_pkcs7_signature_info_st *)`
- Harness design rationale: it reuses the certificate/key and PKCS7 signed-attribute generation pattern from GnuTLS' own `tests/pkcs7-gen.c`, imports the generated PKCS7 object, then installs counting allocator wrappers only for the target API call. `FAIL_AFTER=9` forces `gnutls_strdup()` inside `gnutls_pkcs7_add_attr()` to fail after an attribute node has already been linked.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002
- Workspace directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002/workspace
- Build directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002/build
- PoC directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002/pocs
- Input directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002/inputs
- Run directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002/runs
- Artifact directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002/artifacts
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/gnutls`, sanitizer build `/home/kery-qi/yf/gnutls/build`, `libgnutls.so` above.

## Case

- ID: case-002
- File: lib/x509/pkcs7.c
- Function: gnutls_pkcs7_get_signature_info
- Type: Double Free
- Notes: CSV row 2. The runtime manifestation is ASan heap-use-after-free while traversing a list that was already freed by `gnutls_pkcs7_add_attr()`; this is the precondition to the suspected double cleanup.

## PoC

- Files:
  - /home/kery-qi/yf/gnutls/row-validation-output/case-002/pocs/pkcs7_siginfo_fail_harness.c
  - /home/kery-qi/yf/gnutls/row-validation-output/case-002/pocs/scan_fail_after.sh
  - /home/kery-qi/yf/gnutls/row-validation-output/case-002/build/pkcs7_siginfo_fail_harness
- Build command:
  - `clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -I/home/kery-qi/yf/gnutls/build/lib/includes -I/home/kery-qi/yf/gnutls/lib/includes -I/home/kery-qi/yf/gnutls/build -I/home/kery-qi/yf/gnutls/tests -o /home/kery-qi/yf/gnutls/row-validation-output/case-002/build/pkcs7_siginfo_fail_harness /home/kery-qi/yf/gnutls/row-validation-output/case-002/pocs/pkcs7_siginfo_fail_harness.c -L/home/kery-qi/yf/gnutls/build/lib/.libs -Wl,-rpath,/home/kery-qi/yf/gnutls/build/lib/.libs -lgnutls`
- Confirming command:
  - `bash -lc 'UBSAN_OPTIONS="halt_on_error=0:print_stacktrace=1" ASAN_OPTIONS="abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1" LSAN_OPTIONS="detect_leaks=0" FAIL_AFTER=9 /home/kery-qi/yf/gnutls/row-validation-output/case-002/build/pkcs7_siginfo_fail_harness'`
- Baseline command:
  - same command without `FAIL_AFTER=9`; it exits 0 and prints `get_signature_info ret=0 (Success.), fail_after=0, alloc_count=23`.
- Working directory: /home/kery-qi/yf/gnutls/row-validation-output/case-002
- Environment: ASan fatal, LSan disabled, UBSan non-fatal for the run command. The non-fatal UBSan setting avoids an unrelated accelerated SHA function-pointer diagnostic during PKCS7 generation.
- Timeout: 20 seconds for confirming runs.

## Evidence

- Run logs:
  - Baseline: /home/kery-qi/yf/gnutls/row-validation-output/case-002/runs/20260603T114134Z.stderr.txt and `.stdout.txt`, exit code 0.
  - Confirming run 1: /home/kery-qi/yf/gnutls/row-validation-output/case-002/runs/20260603T114052Z.stderr.txt, exit code -6/SIGABRT.
  - Confirming run 2: /home/kery-qi/yf/gnutls/row-validation-output/case-002/runs/20260603T114115Z.stderr.txt, exit code -6/SIGABRT.
- Sanitizer kind: ASan heap-use-after-free. UBSan also reports an unrelated accelerated SHA function-pointer issue during setup; it is not used as confirmation.
- Relevant excerpt:
  - `ERROR: AddressSanitizer: heap-use-after-free`
  - `READ of size 8`
  - `SUMMARY: AddressSanitizer: heap-use-after-free ... pkcs7-attrs.c:155:13 in gnutls_pkcs7_attrs_deinit`
- Relevant stack/source frames:
  - Read of freed node: `gnutls_pkcs7_attrs_deinit` at `lib/x509/pkcs7-attrs.c:155`
  - Caller cleanup: `gnutls_pkcs7_signature_info_deinit` at `lib/x509/pkcs7.c:476`
  - Target function cleanup: `gnutls_pkcs7_get_signature_info` at `lib/x509/pkcs7.c:746`
  - Prior free: `gnutls_pkcs7_add_attr` at `lib/x509/pkcs7-attrs.c:87`
  - Target call site that triggered the failed add: `gnutls_pkcs7_get_signature_info` at `lib/x509/pkcs7.c:697`
  - Original allocation: `gnutls_pkcs7_add_attr` at `lib/x509/pkcs7-attrs.c:60`

## Reasoning

The harness first verifies the normal path: without allocation failure, `gnutls_pkcs7_get_signature_info()` succeeds and performs 23 target-call allocations. With `FAIL_AFTER=9`, the same API call reaches the signed-attribute loop and calls `gnutls_pkcs7_add_attr(&info->signed_attrs, oid, &tmp, 0)`.

In `gnutls_pkcs7_add_attr()`, an allocation failure after an existing list is present jumps to `fail:`, where the function deinitializes `*list` but does not reset `*list` to `NULL`. Control returns to `gnutls_pkcs7_get_signature_info()` with `info->signed_attrs` still pointing at freed memory. The caller then goes to its `fail:` label and calls `gnutls_pkcs7_signature_info_deinit(info)`, which calls `gnutls_pkcs7_attrs_deinit(info->signed_attrs)`. ASan reports a heap-use-after-free when this second cleanup reads `r->next`; a non-sanitized execution would continue toward freeing already freed list entries.

The ASan stack directly includes the suspected function and source file, and the failure is reproducible in two confirming runs.

## Limitations

- The allocation failure is injected using the exported GnuTLS allocator function pointers to make the error path deterministic. This validates the library cleanup bug; it does not require a malformed DER input.
- The run also emits a non-fatal UBSan function-pointer warning in accelerated SHA code during PKCS7 setup. That warning is unrelated to this row and is not counted as confirmation.
- The orchestrator-provided binary path was `/home/kery-qi/yf/gnutls/build/src`, a directory of CLI tools. The confirming target for this library-mode case is the sanitizer-built `libgnutls.so` under the same build tree.

## Remediation Hint

Avoid leaving stale list heads after `gnutls_pkcs7_add_attr()` fails. Either make `gnutls_pkcs7_add_attr()` set `*list = NULL` after deinitializing the previous list, or change the caller-side error path in `gnutls_pkcs7_get_signature_info()` to avoid deinitializing a list that may have already been freed. The safer API-level fix is to preserve a clear ownership contract and null the list pointer on destructive failure.
