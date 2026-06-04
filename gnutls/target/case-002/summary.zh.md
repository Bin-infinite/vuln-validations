# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:43:53 UTC
- 输出目录: `/home/kery-qi/yf/gnutls/row-validation-output/case-002`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: call to function x86_sha256_update through pointer to incorrect function type 'void (*)(void *, unsigned long, const unsigned char *)'；ASan: heap-use-after-free
- 运行次数: 5
- 原因: `gnutls_pkcs7_get_signature_info()` calls `gnutls_pkcs7_add_attr(&info->signed_attrs, ...)` at `lib/x509/pkcs7.c:697`. On the injected allocation failure, `gnutls_pkcs7_add_attr()` frees the existing list at `lib/x509/pkcs7-attrs.c:87` but leaves `info->signed_attrs` pointing to freed memory. The caller then reaches `fail:` and calls `gnutls_pkcs7_signature_info_deinit(info)` at `lib/x509/pkcs7.c:746`, which traverses the freed list and ASan reports heap-use-after-free before a second free can complete.

## 目标信息

- 仓库: `/home/kery-qi/yf/gnutls`
- Commit: `e21700cebd9f02c89b760fbc4001761c686b490a`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gnutls/build/src`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gnutls/row-validation-output/case-002/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-002`
- 文件: `lib/x509/pkcs7.c`
- 函数: `gnutls_pkcs7_get_signature_info`
- 类型: `Double Free`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: /home/kery-qi/yf/gnutls/row-validation-output/case-002/pocs/pkcs7_siginfo_fail_harness.c
- 为什么必须使用 harness: the defect is in an exported library API and requires a deterministic allocation failure after PKCS7 signed attributes have already been appended. A small harness can drive the public API and set GnuTLS' exported allocation function pointers without editing the repository.
- 关联 lib/library: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so`
- 关联 API/入口点: `gnutls_pkcs7_get_signature_info(gnutls_pkcs7_t, unsigned, gnutls_pkcs7_signature_info_st *)`
- 为什么这样写 harness: it reuses the certificate/key and PKCS7 signed-attribute generation pattern from GnuTLS' own `tests/pkcs7-gen.c`, imports the generated PKCS7 object, then installs counting allocator wrappers only for the target API call. `FAIL_AFTER=9` forces `gnutls_strdup()` inside `gnutls_pkcs7_add_attr()` to fail after an attribute node has already been linked.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T113824Z.stdout.txt) | [stderr](runs/20260603T113824Z.stderr.txt) | [json](runs/20260603T113824Z.run.json) |
| 2 | - | ASan, UBSan | [stdout](runs/20260603T113916Z.stdout.txt) | [stderr](runs/20260603T113916Z.stderr.txt) | [json](runs/20260603T113916Z.run.json) |
| 3 | -6 | ASan, UBSan | [stdout](runs/20260603T114052Z.stdout.txt) | [stderr](runs/20260603T114052Z.stderr.txt) | [json](runs/20260603T114052Z.run.json) |
| 4 | -6 | ASan, UBSan | [stdout](runs/20260603T114115Z.stdout.txt) | [stderr](runs/20260603T114115Z.stderr.txt) | [json](runs/20260603T114115Z.run.json) |
| 5 | 0 | UBSan | [stdout](runs/20260603T114134Z.stdout.txt) | [stderr](runs/20260603T114134Z.stderr.txt) | [json](runs/20260603T114134Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
