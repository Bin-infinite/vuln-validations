# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:31:28 UTC
- 输出目录: `/home/kery-qi/yf/imagemagick/row-validation-output/case-017`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: call to function ConstantString through pointer to incorrect function type 'void *(*)(void *)'；LSan: detected memory leaks
- 运行次数: 6
- 原因: The executable PoC reaches `coders/miff.c:WriteMIFFImage`, forces `AcquireQuantumMemory` for `compress_pixels` to fail at `coders/miff.c:2190`, and LSan shows the unreleased `QuantumInfo` allocation made at `coders/miff.c:2120`.

## 目标信息

- 仓库: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/imagemagick/build/utilities`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/imagemagick/row-validation-output/case-017/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-017`
- 文件: `coders/miff.c`
- 函数: `WriteMIFFImage`
- 类型: `Memory Leak`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T172348Z.stdout.txt) | [stderr](runs/20260603T172348Z.stderr.txt) | [json](runs/20260603T172348Z.run.json) |
| 2 | 0 | UBSan | [stdout](runs/20260603T172422Z.stdout.txt) | [stderr](runs/20260603T172422Z.stderr.txt) | [json](runs/20260603T172422Z.run.json) |
| 3 | 0 | UBSan | [stdout](runs/20260603T172502Z.stdout.txt) | [stderr](runs/20260603T172502Z.stderr.txt) | [json](runs/20260603T172502Z.run.json) |
| 4 | -6 | ASan, UBSan, LSan | [stdout](runs/20260603T172653Z.stdout.txt) | [stderr](runs/20260603T172653Z.stderr.txt) | [json](runs/20260603T172653Z.run.json) |
| 5 | 134 | ASan, UBSan, LSan | [stdout](runs/20260603T172820Z.stdout.txt) | [stderr](runs/20260603T172820Z.stderr.txt) | [json](runs/20260603T172820Z.run.json) |
| 6 | 134 | ASan, UBSan, LSan | [stdout](runs/20260603T172845Z.stdout.txt) | [stderr](runs/20260603T172845Z.stderr.txt) | [json](runs/20260603T172845Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
