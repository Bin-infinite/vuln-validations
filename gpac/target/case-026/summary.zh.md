# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 09:43:40 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-026`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: LSan: detected memory leaks
- 运行次数: 3
- 原因: A crafted MP4 OD track reaches `Media_RewriteODFrame`; the ESDUpdate rewrite path allocates a replacement command, then exits through `err_exit` after `GetESDForTime()` fails for an `mpod` reference to an existing track without a usable sample description. LSan reports leaked allocations with stack frames in `src/isomedia/media_odf.c`.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-026/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-026`
- 文件: `src/isomedia/media_odf.c`
- 函数: `Media_RewriteODFrame`
- 类型: `Memory Leak`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The suspected function is an internal libgpac helper. The harness uses public libgpac APIs to create a minimal MP4 and then call `gf_isom_get_sample()`, which is the stable library entrypoint that dispatches to `Media_RewriteODFrame`.
- 关联 lib/library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- 关联 API/入口点: `gf_isom_open()`, `gf_isom_get_sample()`, and OD sample readback through `Media_GetSample()` -> `Media_RewriteODFrame()`.
- 为什么这样写 harness: `make` mode creates an OD track whose ESDUpdate contains an `ES_ID_Ref` mapped through `mpod` to an existing visual track with no sample description. `read` mode opens only that generated file and requests the OD sample, causing `GetESDForTime()` to fail after the ESDUpdate rewrite command has been allocated.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T093937Z.stdout.txt) | [stderr](runs/20260603T093937Z.stderr.txt) | [json](runs/20260603T093937Z.run.json) |
| 2 | -6 | ASan, LSan | [stdout](runs/20260603T093957Z.stdout.txt) | [stderr](runs/20260603T093957Z.stderr.txt) | [json](runs/20260603T093957Z.run.json) |
| 3 | -6 | ASan, LSan | [stdout](runs/20260603T094037Z.stdout.txt) | [stderr](runs/20260603T094037Z.stderr.txt) | [json](runs/20260603T094037Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
