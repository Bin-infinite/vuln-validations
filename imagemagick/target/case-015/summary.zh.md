# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:21:15 UTC
- 输出目录: `/home/kery-qi/yf/imagemagick/row-validation-output/case-015`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: call to function ConstantString through pointer to incorrect function type 'void *(*)(void *)'；LSan: detected memory leaks
- 运行次数: 4
- 原因: A CLI-controlled TIFF tile geometry forces `GetTIFFInfo()` to fail in `WriteTIFFImage()`. The early `ThrowWriterException` return at `coders/tiff.c:4046` skips cleanup for the already opened `TIFF *` and the acquired `QuantumInfo *`, and LSan reports allocations from `WriteTIFFImage()` in two repeated runs.

## 目标信息

- 仓库: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/imagemagick/build/utilities/magick`
- 二进制 SHA-256: `6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4`
- 记录来源: `/home/kery-qi/yf/imagemagick/row-validation-output/case-015/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-015`
- 文件: `coders/tiff.c`
- 函数: `WriteTIFFImage`
- 类型: `Memory Leak`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T122249Z.stdout.txt) | [stderr](runs/20260603T122249Z.stderr.txt) | [json](runs/20260603T122249Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T171551Z.stdout.txt) | [stderr](runs/20260603T171551Z.stderr.txt) | [json](runs/20260603T171551Z.run.json) |
| 3 | -6 | ASan, UBSan, LSan | [stdout](runs/20260603T171634Z.stdout.txt) | [stderr](runs/20260603T171634Z.stderr.txt) | [json](runs/20260603T171634Z.run.json) |
| 4 | -6 | ASan, UBSan, LSan | [stdout](runs/20260603T171747Z.stdout.txt) | [stderr](runs/20260603T171747Z.stderr.txt) | [json](runs/20260603T171747Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
