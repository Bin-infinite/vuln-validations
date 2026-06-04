# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:40:26 UTC
- 输出目录: `/home/kery-qi/yf/imagemagick/row-validation-output/case-022`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: call to function ConstantString through pointer to incorrect function type 'void *(*)(void *)'；LSan: detected memory leaks
- 运行次数: 2
- 原因: The sanitizer-built ImageMagick executable reaches `coders/miff.c:WriteMIFFImage`, allocates `quantum_info` at line 2120, then fails the later `compress_pixels` allocation at line 2190 under a 16 MiB max-memory-request policy. `ThrowWriterException` returns without destroying `quantum_info`, and both captured runs report the same leak stack.

## 目标信息

- 仓库: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/imagemagick/build/utilities`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/imagemagick/row-validation-output/case-022/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-022`
- 文件: `coders/miff.c`
- 函数: `WriteMIFFImage`
- 类型: `Memory Leak`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | ASan, UBSan, LSan | [stdout](runs/20260603T173825Z.stdout.txt) | [stderr](runs/20260603T173825Z.stderr.txt) | [json](runs/20260603T173825Z.run.json) |
| 2 | 1 | ASan, UBSan, LSan | [stdout](runs/20260603T173829Z.stdout.txt) | [stderr](runs/20260603T173829Z.stderr.txt) | [json](runs/20260603T173829Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
