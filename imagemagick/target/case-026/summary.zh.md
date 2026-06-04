# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 12:36:48 UTC
- 输出目录: `/home/kery-qi/yf/imagemagick/row-validation-output/case-026`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: call to function ConstantString through pointer to incorrect function type 'void *(*)(void *)'；LSan: detected memory leaks
- 运行次数: 4
- 原因: The sanitizer-built `magick` executable reaches `TIFFWritePhotoshopLayers` through TIFF output with `-define tiff:write-layers=true`, and LeakSanitizer reports leaked allocations whose stack includes `CloneImage` at `MagickCore/image.c:817` called by `TIFFWritePhotoshopLayers` at `coders/tiff.c:3179`, then `WriteTIFFImage` at `coders/tiff.c:4013`.

## 目标信息

- 仓库: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/imagemagick/build/utilities`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/imagemagick/row-validation-output/case-026/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-026`
- 文件: `coders/tiff.c`
- 函数: `TIFFWritePhotoshopLayers`
- 类型: `Memory Leak`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T123208Z.stdout.txt) | [stderr](runs/20260603T123208Z.stderr.txt) | [json](runs/20260603T123208Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T123247Z.stdout.txt) | [stderr](runs/20260603T123247Z.stderr.txt) | [json](runs/20260603T123247Z.run.json) |
| 3 | 1 | ASan, UBSan, LSan | [stdout](runs/20260603T123342Z.stdout.txt) | [stderr](runs/20260603T123342Z.stderr.txt) | [json](runs/20260603T123342Z.run.json) |
| 4 | 1 | ASan, UBSan, LSan | [stdout](runs/20260603T123428Z.stdout.txt) | [stderr](runs/20260603T123428Z.stderr.txt) | [json](runs/20260603T123428Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
