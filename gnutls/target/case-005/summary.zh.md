# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:46:27 UTC
- 输出目录: `/home/kery-qi/yf/gnutls/row-validation-output/case-005`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: call to function (unknown) through pointer to incorrect function type 'void (*)(void *, unsigned long, const unsigned char *)'；ASan: SEGV；UBSan: call to function x86_sha256_update through pointer to incorrect function type 'void (*)(void *, unsigned long, const unsigned char *)'
- 运行次数: 3
- 原因: The confirming runs reach `wrap_x86_hash_fast` in `lib/accelerated/x86/sha-x86-ssse3.c`, then call `x86_sha256_update` and the SSSE3 SHA-256 block routine with the NULL data pointer, producing a reproducible AddressSanitizer SEGV.

## 目标信息

- 仓库: `/home/kery-qi/yf/gnutls`
- Commit: `e21700cebd9f02c89b760fbc4001761c686b490a`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gnutls/build/src`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gnutls/row-validation-output/case-005/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-005`
- 文件: `lib/accelerated/x86/sha-x86-ssse3.c`
- 函数: `wrap_x86_hash_fast`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: A harness is needed because the vulnerable code is a library digest backend and the supplied sanitizer path is not an executable that can be driven directly to this internal backend with a file or command-line input.
- 关联 lib/library: `/home/kery-qi/yf/gnutls/build/lib/.libs/libgnutls.so.30.34.5` (`libgnutls`)
- 关联 API/入口点: Public API `gnutls_hash_fast(GNUTLS_DIG_SHA256, NULL, 64, digest)`, which calls `_gnutls_hash_fast`, then the registered `.fast` backend `wrap_x86_hash_fast`.
- 为什么这样写 harness: The harness initializes GnuTLS, forces the available SSSE3 provider with `GNUTLS_CPUID_OVERRIDE=0x4`, and passes a NULL input pointer with a 64-byte length so the accelerated update path must process one SHA-256 block from address zero.
- Harness 证据角色: Confirming evidence. The harness links against the sanitized local `libgnutls` and reaches the suspected source stack in two reproduced captured runs.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -13 | UBSan | [stdout](runs/20260603T114253Z.stdout.txt) | [stderr](runs/20260603T114253Z.stderr.txt) | [json](runs/20260603T114253Z.run.json) |
| 2 | -6 | ASan, UBSan | [stdout](runs/20260603T114352Z.stdout.txt) | [stderr](runs/20260603T114352Z.stderr.txt) | [json](runs/20260603T114352Z.run.json) |
| 3 | -6 | ASan, UBSan | [stdout](runs/20260603T114424Z.stdout.txt) | [stderr](runs/20260603T114424Z.stderr.txt) | [json](runs/20260603T114424Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
