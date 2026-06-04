# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:12:49 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-009`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: call to function sdb_hash through pointer to incorrect function type 'unsigned int (*)(const void *)'；UBSan: signed integer overflow: 1 + 2147483647 cannot be represented in type 'int'；UBSan: signed integer overflow: -2147483648 - 1 cannot be represented in type 'int'
- 运行次数: 5
- 原因: the crafted `r_print_format2` format `b[2147483647]X` makes a one-byte field advance `i` to 1, then the `X` hexpairs field returns `INT_MAX`; `r_print_format_internal` overflows `i += size` at `format2.c:2532`, the immediate caller of the suspected `r_print_format_hexpairs` function.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-009`
- 文件: `libr/util/format2.c`
- 函数: `r_print_format_hexpairs`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: the vulnerable helper is static and the executable command path is blocked by an older formatter preflight before the `r_print_format2` call; calling the exported library API is the smallest stable way to validate the row's `format2.c` code.
- 关联 lib/library: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- 关联 API/入口点: `r_print_format2(RPrint *p, ut64 seek, const ut8 *buf, int len, const char *fmt, int mode, const char *setval, const char *field)`
- 为什么这样写 harness: the harness allocates an `RPrint`, supplies a fixed 16-byte buffer, and calls `r_print_format2(..., "b[2147483647]X", R_PRINT_JSON, NULL, NULL)`. JSON mode avoids massive hexpair text output while still exercising `r_print_format_hexpairs`; the leading `b` makes `i == 1`, so adding the `X` field's returned `INT_MAX` count overflows deterministically.
- Harness 证据角色: confirming evidence

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T170436Z.stdout.txt) | [stderr](runs/20260603T170436Z.stderr.txt) | [json](runs/20260603T170436Z.run.json) |
| 2 | 127 | 无 | [stdout](runs/20260603T170855Z.stdout.txt) | [stderr](runs/20260603T170855Z.stderr.txt) | [json](runs/20260603T170855Z.run.json) |
| 3 | 1 | UBSan | [stdout](runs/20260603T170942Z.stdout.txt) | [stderr](runs/20260603T170942Z.stderr.txt) | [json](runs/20260603T170942Z.run.json) |
| 4 | 0 | UBSan | [stdout](runs/20260603T171003Z.stdout.txt) | [stderr](runs/20260603T171003Z.stderr.txt) | [json](runs/20260603T171003Z.run.json) |
| 5 | 0 | UBSan | [stdout](runs/20260603T171030Z.stdout.txt) | [stderr](runs/20260603T171030Z.stderr.txt) | [json](runs/20260603T171030Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
