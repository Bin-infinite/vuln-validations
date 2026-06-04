# GnuTLS 最新版本 4 个漏洞复验汇总

- 最新版本来源：`origin/master`
- 最新提交：`0b9fcb47c734191695b7b7812a0ba30a5c712b9f`
- 提交时间：`2026-06-02 10:05:44 +0900`
- 提交标题：`Merge branch 'wip/dueno/security-policy' into 'master'`
- configure 版本：`3.8.13 shared 72:0:42`
- sanitizer 构建：`clang -fsanitize=address,undefined`
- Nettle/Hogweed：本地构建 `3.10.2`
- 验证库：`/home/kery-qi/yf/gnutls-latest-scratch/build-latest-asan/lib/.libs/libgnutls.so.30.42.0`
- 验证库 SHA-256：`ff527575880ce73ee6f18fe96d369dd91320b8be3d11c354dd44f947ad50ee86`

结论：4/4 仍存在，均在最新 `origin/master` 的 sanitizer 构建上复现成功。

| Case | 位置 | 类型 | 最新版本结论 | 关键证据 |
| --- | --- | --- | --- | --- |
| case-002 | `lib/x509/pkcs7.c::gnutls_pkcs7_get_signature_info` | Double Free / UAF 清理路径 | confirmed | `FAIL_AFTER=9` 两次触发 ASan `heap-use-after-free`；栈包含 `gnutls_pkcs7_get_signature_info`、`gnutls_pkcs7_add_attr`、`gnutls_pkcs7_attrs_deinit` |
| case-003 | `lib/nettle/mac.c::wrap_nettle_mac_fast` | NULL Pointer Dereference | confirmed | `gnutls_hmac_fast(..., NULL, 1, ...)` 触发 ASan zero-page READ；栈命中 `wrap_nettle_mac_fast:493` |
| case-004 | `lib/accelerated/x86/hmac-x86-ssse3.c::wrap_x86_hmac_fast` | NULL Pointer Dereference | confirmed | `gnutls_hmac_fast(..., key=NULL, keylen=16, ...)` 触发 ASan zero-page READ；栈命中 `wrap_x86_hmac_fast:280` |
| case-005 | `lib/accelerated/x86/sha-x86-ssse3.c::wrap_x86_hash_fast` | NULL Pointer Dereference | confirmed | `gnutls_hash_fast(SHA256, NULL, 64, ...)` 触发 ASan zero-page READ；栈命中 `wrap_x86_hash_fast:357` |

## 证据日志

- case-002 baseline：`/home/kery-qi/yf/gnutls-latest-validation/case-002/runs/baseline.stderr.txt`
- case-002 confirmed：`/home/kery-qi/yf/gnutls-latest-validation/case-002/runs/fail_after_9_run1.stderr.txt`
- case-003 confirmed：`/home/kery-qi/yf/gnutls-latest-validation/case-003/runs/hmac_null_text_sym_run1.stderr.txt`
- case-004 confirmed：`/home/kery-qi/yf/gnutls-latest-validation/case-004/runs/hmac_key_null_sym_run1.stderr.txt`
- case-005 confirmed：`/home/kery-qi/yf/gnutls-latest-validation/case-005/runs/hash_null_text_sym_run1.stderr.txt`

## 构建/运行说明

- 复验没有修改原始仓库 `/home/kery-qi/yf/gnutls`。
- 最新源码和构建位于 `/home/kery-qi/yf/gnutls-latest-scratch`。
- harness 和运行日志位于 `/home/kery-qi/yf/gnutls-latest-validation`。
- 4 个 harness 均通过 RUNPATH 链接到最新 sanitizer 版 `libgnutls.so` 和本地 Nettle 3.10.2。
