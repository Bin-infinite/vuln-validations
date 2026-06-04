# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:38:28 UTC
- 输出目录: `/home/kery-qi/yf/imagemagick/row-validation-output/case-019`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: call to function ConstantString through pointer to incorrect function type 'void *(*)(void *)'；LSan: detected memory leaks
- 运行次数: 8
- 原因: A MagickCore harness reproducibly drives `WriteVIFFImage` into the colormapped `AcquireQuantumMemory()` failure path after `pixel_info` has been allocated. `ThrowWriterException` returns without `RelinquishVirtualMemory(pixel_info)`, and LSan reports the leaked allocation with a stack through `coders/viff.c:1101`.

## 目标信息

- 仓库: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/imagemagick/build/utilities`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-019`
- 文件: `coders/viff.c`
- 函数: `WriteVIFFImage`
- 类型: `Memory Leak`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/pocs/viff_leak_harness.c
- 为什么必须使用 harness: the defect is in a MagickCore library encoder error path, and the executable CLI could not reliably force the required post-`pixel_info` allocation failure without source changes.
- 关联 lib/library: /home/kery-qi/yf/imagemagick/build/MagickCore/.libs/libMagickCore-7.Q16HDRI.so (`libMagickCore`).
- 关联 API/入口点: public `ReadImage()` loads a PNG palette image, then public `WriteImage()` dispatches to the internal VIFF encoder `WriteVIFFImage`.
- 为什么这样写 harness: the harness first reads a valid non-gray `PseudoClass` PNG normally, then installs `SetMagickMemoryMethods()` handlers that return `NULL` only for `3 * image->colors` bytes. For the current input this is 720 bytes, the exact `viff_colormap` allocation size at `coders/viff.c:1146`. This makes the allocation failure deterministic without modifying repository source.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T172741Z.stdout.txt) | [stderr](runs/20260603T172741Z.stderr.txt) | [json](runs/20260603T172741Z.run.json) |
| 2 | 0 | UBSan | [stdout](runs/20260603T172819Z.stdout.txt) | [stderr](runs/20260603T172819Z.stderr.txt) | [json](runs/20260603T172819Z.run.json) |
| 3 | 3 | ASan, LSan | [stdout](runs/20260603T173200Z.stdout.txt) | [stderr](runs/20260603T173200Z.stderr.txt) | [json](runs/20260603T173200Z.run.json) |
| 4 | 3 | ASan, LSan | [stdout](runs/20260603T173202Z.stdout.txt) | [stderr](runs/20260603T173202Z.stderr.txt) | [json](runs/20260603T173202Z.run.json) |
| 5 | 0 | ASan, LSan | [stdout](runs/20260603T173434Z.stdout.txt) | [stderr](runs/20260603T173434Z.stderr.txt) | [json](runs/20260603T173434Z.run.json) |
| 6 | 3 | ASan, LSan | [stdout](runs/20260603T173437Z.stdout.txt) | [stderr](runs/20260603T173437Z.stderr.txt) | [json](runs/20260603T173437Z.run.json) |
| 7 | 0 | ASan, LSan | [stdout](runs/20260603T173529Z.stdout.txt) | [stderr](runs/20260603T173529Z.stderr.txt) | [json](runs/20260603T173529Z.run.json) |
| 8 | 0 | ASan, LSan | [stdout](runs/20260603T173532Z.stdout.txt) | [stderr](runs/20260603T173532Z.stderr.txt) | [json](runs/20260603T173532Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
