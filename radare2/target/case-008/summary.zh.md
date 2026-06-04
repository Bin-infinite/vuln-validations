# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:03:32 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-008`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan 在 `../libr/core/cmd_anal.inc.c:9857:6` 报告 `signed integer overflow: 268435456 * 8 cannot be represented in type 'int'`；该栈帧位于 `cmd_anal_opcode`，随后调用 `core_anal_bytes`。日志中另有启动阶段的 UBSan function-pointer 噪声，未作为确认依据。
- 运行次数: 3
- 原因: The crafted `aos 268435456` command causes `cmd_anal_opcode`, the immediate caller of `core_anal_bytes`, to compute `l *= 8` in signed `int`; UBSan reports that `268435456 * 8` cannot be represented.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/radare2/row-validation-output/case-008/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-008`
- 文件: `libr/core/cmd_anal.inc.c`
- 函数: `core_anal_bytes`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T170002Z.stdout.txt) | [stderr](runs/20260603T170002Z.stderr.txt) | [json](runs/20260603T170002Z.run.json) |
| 2 | 0 | UBSan | [stdout](runs/20260603T170053Z.stdout.txt) | [stderr](runs/20260603T170053Z.stderr.txt) | [json](runs/20260603T170053Z.run.json) |
| 3 | 0 | UBSan | [stdout](runs/20260603T170054Z.stdout.txt) | [stderr](runs/20260603T170054Z.stderr.txt) | [json](runs/20260603T170054Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
