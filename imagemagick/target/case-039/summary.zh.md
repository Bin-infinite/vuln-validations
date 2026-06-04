# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 13:18:30 UTC
- 输出目录: `/home/kery-qi/yf/imagemagick/row-validation-output/case-039`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan 在 `coders/ps.c:693` 和 `coders/ps.c:695` 报告 `1e+20 is outside the range of representable values of type 'long'`，调用栈直接包含 `ReadPSImage`。
- 运行次数: 4
- 原因: 构造的 EPS 文件通过正常的 ImageMagick `magick identify` 可执行程序路径解析，超大 `%%BoundingBox` 稳定触发 `ReadPSImage` 中的 bounding-box 到 page geometry 转换。前两个运行先因无关的 `MagickCore/splay-tree.c` UBSan 诊断终止；后两个运行使用 `halt_on_error=0` 继续执行并复现目标诊断。

## 目标信息

- 仓库: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/imagemagick/build/utilities`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/imagemagick/row-validation-output/case-039/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-039`
- 文件: `coders/ps.c`
- 函数: `ReadPSImage`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T131451Z.stdout.txt) | [stderr](runs/20260603T131451Z.stderr.txt) | [json](runs/20260603T131451Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T131508Z.stdout.txt) | [stderr](runs/20260603T131508Z.stderr.txt) | [json](runs/20260603T131508Z.run.json) |
| 3 | 1 | UBSan | [stdout](runs/20260603T131543Z.stdout.txt) | [stderr](runs/20260603T131543Z.stderr.txt) | [json](runs/20260603T131543Z.run.json) |
| 4 | 1 | UBSan | [stdout](runs/20260603T131601Z.stdout.txt) | [stderr](runs/20260603T131601Z.stderr.txt) | [json](runs/20260603T131601Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
