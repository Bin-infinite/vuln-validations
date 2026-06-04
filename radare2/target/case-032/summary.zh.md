# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:35:18 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-032`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: ASan `heap-use-after-free`，读访问位置为 `r_core_bin_load`，源码位置 `libr/core/cfile.c:782:14`；释放路径来自同一次 `r_core_bin_load` 中执行 `cmd.load=o-.` 后进入 `cmd_open`/`r_io_desc_close`。
- 运行次数: 4
- 原因: 使用 sanitizer 构建的 `radare2` 可执行文件运行 `cmd.load=o-.` 会在 `r_core_bin_load` 仍持有缓存的 `desc` 指针时关闭当前 IO 描述符；随后同一函数继续读取该已释放对象，ASan 在目标函数和目标文件中报告 UAF。

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-032`
- 文件: `libr/core/cfile.c`
- 函数: `r_core_bin_load`
- 类型: `Use After Free`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | UBSan | [stdout](runs/20260603T173222Z.stdout.txt) | [stderr](runs/20260603T173222Z.stderr.txt) | [json](runs/20260603T173222Z.run.json) |
| 2 | 0 | UBSan | [stdout](runs/20260603T173231Z.stdout.txt) | [stderr](runs/20260603T173231Z.stderr.txt) | [json](runs/20260603T173231Z.run.json) |
| 3 | -6 | ASan, UBSan | [stdout](runs/20260603T173309Z.stdout.txt) | [stderr](runs/20260603T173309Z.stderr.txt) | [json](runs/20260603T173309Z.run.json) |
| 4 | -6 | ASan, UBSan | [stdout](runs/20260603T173332Z.stdout.txt) | [stderr](runs/20260603T173332Z.stderr.txt) | [json](runs/20260603T173332Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
