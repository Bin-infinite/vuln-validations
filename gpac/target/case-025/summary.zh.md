# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 09:40:05 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-025`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: LSan: detected memory leaks
- 运行次数: 5
- 原因: A fragmented MP4 with an empty `trun` reaches `MergeTrack` with fragment-boundary signaling enabled. `MergeTrack` allocates a cloned fragment-template bitstream, but because there are no samples, execution never reaches `stbl_AppendTrafMap`, the only path that transfers ownership of `moof_template`.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-025/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-025`
- 文件: `src/isomedia/track.c`
- 函数: `MergeTrack`
- 类型: `Memory Leak`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T093144Z.stdout.txt) | [stderr](runs/20260603T093144Z.stderr.txt) | [json](runs/20260603T093144Z.run.json) |
| 2 | 0 | 无 | [stdout](runs/20260603T093229Z.stdout.txt) | [stderr](runs/20260603T093229Z.stderr.txt) | [json](runs/20260603T093229Z.run.json) |
| 3 | 0 | 无 | [stdout](runs/20260603T093433Z.stdout.txt) | [stderr](runs/20260603T093433Z.stderr.txt) | [json](runs/20260603T093433Z.run.json) |
| 4 | -6 | ASan, LSan | [stdout](runs/20260603T093547Z.stdout.txt) | [stderr](runs/20260603T093547Z.stderr.txt) | [json](runs/20260603T093547Z.run.json) |
| 5 | -6 | ASan, LSan | [stdout](runs/20260603T093653Z.stdout.txt) | [stderr](runs/20260603T093653Z.stderr.txt) | [json](runs/20260603T093653Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
