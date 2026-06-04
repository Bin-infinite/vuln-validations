# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:25:19 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-012`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: ASan: FPE；UBSan: division by zero
- 运行次数: 2
- 原因: `rebase_bytes_v2` divides and takes modulo by `rebase_info->page_size` without checking for zero, and the harness drives that field to zero using a minimal dyld-cache slide-info v2 setup.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/radare2/row-validation-output/case-012/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-012`
- 文件: `libr/io/p/io_dsc.c`
- 函数: `rebase_bytes_v2`
- 类型: `Divide By Zero`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: `rebase_bytes_v2` is a static internal entrypoint of the `dsc` IO plugin, and the sanitized executable in this checkout does not register `dsc://`; a library harness is necessary to reach the compiled library code for this case.
- 关联 lib/library: `/home/kery-qi/yf/radare2/build/libr/io/libr_io.so.6.0.0` and source file `/home/kery-qi/yf/radare2/libr/io/p/io_dsc.c`
- 关联 API/入口点: internal `rebase_bytes_v2(RIODscSlice *, RDyldRebaseInfo2 *, ut8 *, ut64, int, ut64)` included from the original source file.
- 为什么这样写 harness: The harness includes the original `io_dsc.c`, constructs the minimum `RIODscSlice` and `RDyldRebaseInfo2` state, sets `page_size` to zero, and calls `rebase_bytes_v2` with an 8-byte buffer so execution reaches the divisor at `io_dsc.c:1197`.
- Harness 证据角色: confirming evidence; the sanitizer stack frames point to the original `libr/io/p/io_dsc.c` function and the harness caller.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | ASan, UBSan | [stdout](runs/20260603T171306Z.stdout.txt) | [stderr](runs/20260603T171306Z.stderr.txt) | [json](runs/20260603T171306Z.run.json) |
| 2 | 1 | ASan, UBSan | [stdout](runs/20260603T171318Z.stdout.txt) | [stderr](runs/20260603T171318Z.stderr.txt) | [json](runs/20260603T171318Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
