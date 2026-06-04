# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:39:31 UTC
- 输出目录: `/home/kery-qi/yf/gnutls/row-validation-output/case-003`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: 确认证据为 ASan: SEGV / null read，栈中包含 `wrap_nettle_mac_fast` at `lib/nettle/mac.c:446`；另有 1 次探索性运行触发无关的 x86 HMAC UBSan 诊断，未作为确认依据
- 运行次数: 3
- 原因: 最小 harness 通过公开 API `gnutls_hmac_fast()` 传入 `ptext == NULL` 且 `ptext_len == 1`；ASan 栈到达 `wrap_nettle_mac_fast` at `lib/nettle/mac.c:446`，该处将未检查的 null `text` 指针传给 `nettle_sha256_update`。

## 目标信息

- 仓库: `/home/kery-qi/yf/gnutls`
- Commit: `e21700cebd9f02c89b760fbc4001761c686b490a`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gnutls/build/src`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gnutls/row-validation-output/case-003/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-003`
- 文件: `lib/nettle/mac.c`
- 函数: `wrap_nettle_mac_fast`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The suspected function is internal library code and is not directly invokable through the provided `build/src` command directory; a library harness is the smallest stable way to reach it through the supported public API.
- 关联 lib/library: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5`
- 关联 API/入口点: `gnutls_hmac_fast(GNUTLS_MAC_SHA256, key, 16, NULL, 1, digest)`
- 为什么这样写 harness: The harness initializes GnuTLS, supplies a valid 16-byte key and digest buffer, disables CPU crypto acceleration with `GNUTLS_CPUID_OVERRIDE=0x1`, and passes a null text pointer with nonzero length so execution reaches the plain Nettle backend path under test.
- Harness 证据角色: confirming evidence

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | UBSan | [stdout](runs/20260603T113529Z.stdout.txt) | [stderr](runs/20260603T113529Z.stderr.txt) | [json](runs/20260603T113529Z.run.json) |
| 2 | -6 | ASan | [stdout](runs/20260603T113619Z.stdout.txt) | [stderr](runs/20260603T113619Z.stderr.txt) | [json](runs/20260603T113619Z.run.json) |
| 3 | -6 | ASan | [stdout](runs/20260603T113636Z.stdout.txt) | [stderr](runs/20260603T113636Z.stderr.txt) | [json](runs/20260603T113636Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
