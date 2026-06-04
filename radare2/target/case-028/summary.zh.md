# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:31:56 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-028`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: signed integer overflow: 2147483639 + 31 cannot be represented in type 'int'
- 运行次数: 3
- 原因: Two captured validator runs reproduce `signed integer overflow: 2147483639 + 31 cannot be represented in type 'int'` at `libr/util/str.c:956`.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/radare2/row-validation-output/case-028/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-028`
- 文件: `libr/util/str.c`
- 函数: `r_str_replace`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The suspected code is a utility-library string API rather than a standalone parser with a single executable input format. A harness is needed to call `r_str_replace` directly with controlled `str`, `key`, and `val` operands.
- 关联 lib/library: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- 关联 API/入口点: `r_str_replace(char *str, const char *key, const char *val, int g)`
- 为什么这样写 harness: The harness allocates a minimal mutable string and calls the exported API. It interposes `strlen` only while the API call is active to model the boundary condition where `slen` is near `INT_MAX` and `vlen - klen` is positive. This drives the exact signed `int` addition in the library without requiring a multi-gigabyte allocation in the validation workspace.
- Harness 证据角色: confirming evidence for the library-harness validation mode.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | 无 | [stdout](runs/20260603T172845Z.stdout.txt) | [stderr](runs/20260603T172845Z.stderr.txt) | [json](runs/20260603T172845Z.run.json) |
| 2 | 1 | UBSan | [stdout](runs/20260603T172920Z.stdout.txt) | [stderr](runs/20260603T172920Z.stderr.txt) | [json](runs/20260603T172920Z.run.json) |
| 3 | 1 | UBSan | [stdout](runs/20260603T172932Z.stdout.txt) | [stderr](runs/20260603T172932Z.stderr.txt) | [json](runs/20260603T172932Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
