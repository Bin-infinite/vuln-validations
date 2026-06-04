# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:21:51 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-014`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: signed integer overflow: 255 * 2147483647 cannot be represented in type 'int'
- 运行次数: 3
- 原因: The sanitizer-built `ffmpeg` executable reproducibly aborts with UBSan when the `convolution` video filter is given a maximal signed 32-bit matrix coefficient. The stack reaches `libavfilter/vf_convolution.c:467` in `filter_3x3`, called directly from the suspected `filter_slice` worker at `libavfilter/vf_convolution.c:624`.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-014/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-014`
- 文件: `libavfilter/vf_convolution.c`
- 函数: `filter_slice`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T111723Z.stdout.txt) | [stderr](runs/20260603T111723Z.stderr.txt) | [json](runs/20260603T111723Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T111817Z.stdout.txt) | [stderr](runs/20260603T111817Z.stderr.txt) | [json](runs/20260603T111817Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T112028Z.stdout.txt) | [stderr](runs/20260603T112028Z.stderr.txt) | [json](runs/20260603T112028Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
