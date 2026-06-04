# Sanitizer 漏洞验证报告

- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-010`
- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 验证结论

- 结论: 成功验证
- 状态: `confirmed`
- 未成功验证: 否
- 验证模式: `library-harness`
- 运行次数: 5 次记录，其中最后 2 次为目标函数确认运行
- 核心原因: 自编 library harness 直接到达 `r_print_format_hexpairs`，UBSan 在 `libr/util/format.c:971` 报告 `buf[i + j]` 中的有符号 `int` 加法溢出。

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- Sanitizer 构建: `/home/kery-qi/yf/radare2/build`
- 相关库: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- 相关库 SHA-256: `aec607124c7b0b8dc0a5fd16ba4d29c4ee9722970303bb7f20f3a6f5a912aad8`
- Sanitizer: ASan + UBSan (`b_sanitize=address,undefined`)

## Case 信息

- ID: `case-010`
- 文件: `libr/util/format.c`
- 函数: `r_print_format_hexpairs`
- 类型: `Integer Overflow`
- CSV 行号: 10

## Harness 说明

- Harness: `/home/kery-qi/yf/radare2/row-validation-output/case-010/pocs/hexpairs_direct_harness.c`
- 关联 lib/library: `libr_util` 中的格式化实现；确认运行调用静态内部入口 `r_print_format_hexpairs`。
- 为什么必须使用 harness: 目标函数是 `static` helper。通过导出的 `r_print_format` API 构造接近 `INT_MAX` 的状态时，调度层会先在 `len + 2` 处触发另一个 UBSan 溢出，无法隔离验证本行指定的 helper。
- 为什么这样写 harness: 包含原始 `format.c` 翻译单元，创建覆盖到 `INT_MAX` 的稀疏匿名映射，将 `i` 设为 `INT_MAX - 1`、`size` 设为 3。前两次读取有效，第三次循环计算 `i + j` 时发生有符号整数溢出。
- 证据角色: 确认证据。导出 API harness 的运行只作为辅助背景，不作为本 case 的确认依据。

## Sanitizer 证据

- 确认运行 1: `/home/kery-qi/yf/radare2/row-validation-output/case-010/runs/20260603T170948Z.stderr.txt`
- 确认运行 2: `/home/kery-qi/yf/radare2/row-validation-output/case-010/runs/20260603T171007Z.stderr.txt`
- Exit code: 1
- Sanitizer: UBSan
- 关键诊断: `runtime error: signed integer overflow: 2 + 2147483646 cannot be represented in type 'int'`
- 关键栈帧: `r_print_format_hexpairs /home/kery-qi/yf/radare2/libr/util/format.c:971`

## 结论说明

该 case 已成功验证。证据直接落在 CSV 指定的 `r_print_format_hexpairs` 函数和 `libr/util/format.c` 文件中，且连续两次确认运行稳定复现。限制是确认方式为 library harness，未证明完整 CLI 输入路径；原因是公开调度 API 在相同边界状态下会先触发调度层的独立整数溢出。
