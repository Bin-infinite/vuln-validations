# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:23:45 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: signed integer overflow: 2000000 * 1074 cannot be represented in type 'int'
- 运行次数: 5
- 原因: The sanitizer-built `ffmpeg` executable reaches `libavfilter/vf_estdif.c:356` with a tall `gray` frame and 2048 complex-filter threads. UBSan reports that `2000000 * 1074` cannot be represented in `int`.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build/ffmpeg`
- 二进制 SHA-256: `ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6`
- 记录来源: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-012/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-012`
- 文件: `libavfilter/vf_estdif.c`
- 函数: `deinterlace_slice`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T111332Z.stdout.txt) | [stderr](runs/20260603T111332Z.stderr.txt) | [json](runs/20260603T111332Z.run.json) |
| 2 | 0 | 无 | [stdout](runs/20260603T111537Z.stdout.txt) | [stderr](runs/20260603T111537Z.stderr.txt) | [json](runs/20260603T111537Z.run.json) |
| 3 | 234 | 无 | [stdout](runs/20260603T111654Z.stdout.txt) | [stderr](runs/20260603T111654Z.stderr.txt) | [json](runs/20260603T111654Z.run.json) |
| 4 | -6 | UBSan | [stdout](runs/20260603T111841Z.stdout.txt) | [stderr](runs/20260603T111841Z.stderr.txt) | [json](runs/20260603T111841Z.run.json) |
| 5 | -6 | UBSan | [stdout](runs/20260603T111921Z.stdout.txt) | [stderr](runs/20260603T111921Z.stderr.txt) | [json](runs/20260603T111921Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
