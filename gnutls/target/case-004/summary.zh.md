# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:40:16 UTC
- 输出目录: `/home/kery-qi/yf/gnutls/row-validation-output/case-004`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: call to function x86_hmac_sha1_set_key through pointer to incorrect function type 'void (*)(void *, unsigned long, const unsigned char *)'；ASan: SEGV
- 运行次数: 3
- 原因: A public `gnutls_hmac_fast()` call with `key == NULL` and `keylen == 16` reaches the x86 SSSE3 accelerated HMAC provider and dereferences the null key during `ctx.setkey(&ctx, key_size, key)`.

## 目标信息

- 仓库: `/home/kery-qi/yf/gnutls`
- Commit: `e21700cebd9f02c89b760fbc4001761c686b490a`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gnutls/build/src`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gnutls/row-validation-output/case-004/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-004`
- 文件: `lib/accelerated/x86/hmac-x86-ssse3.c`
- 函数: `wrap_x86_hmac_fast`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: This is library code with a static internal function, so a minimal linked harness is needed to call the public API and let GnuTLS select the registered accelerated provider.
- 关联 lib/library: `libgnutls` at `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`
- 关联 API/入口点: `gnutls_hmac_fast(GNUTLS_MAC_SHA1, key, keylen, ptext, ptext_len, digest)`
- 为什么这样写 harness: The harness calls `gnutls_global_init()`, then invokes `gnutls_hmac_fast()` with `GNUTLS_CPUID_OVERRIDE=0x4` to force SSSE3 provider registration and passes `NULL` as the key with a nonzero key length. Other buffers are valid so the sanitizer report isolates the null-key path.
- Harness 证据角色: Confirming evidence

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | UBSan | [stdout](runs/20260603T113636Z.stdout.txt) | [stderr](runs/20260603T113636Z.stderr.txt) | [json](runs/20260603T113636Z.run.json) |
| 2 | 1 | ASan, UBSan | [stdout](runs/20260603T113706Z.stdout.txt) | [stderr](runs/20260603T113706Z.stderr.txt) | [json](runs/20260603T113706Z.run.json) |
| 3 | 1 | ASan, UBSan | [stdout](runs/20260603T113801Z.stdout.txt) | [stderr](runs/20260603T113801Z.stderr.txt) | [json](runs/20260603T113801Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
