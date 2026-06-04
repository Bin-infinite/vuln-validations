# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:40:41 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: LSan: detected memory leaks
- 运行次数: 3
- 原因: The leak stack allocates a dynamic AVIO buffer in `write_parameter_block()` and returns through the recon-gain invalid-parameter error path before `ffio_free_dyn_buf()` is reached.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-023`
- 文件: `libavformat/iamf_writer.c`
- 函数: `write_parameter_block`
- 类型: `Memory Leak`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness.c`
- 为什么必须使用 harness: The suspected leak depends on a recon-gain packet side-data object and an IAMF parameter definition whose `audio_element->celement` is null after `avio_open_dyn_buf()` succeeds. That internal state is not constructible from the `ffmpeg` CLI stream-group options.
- 关联 lib/library: `/home/kery-qi/yf/ffmpeg/build/libavformat/libavformat.a`
- 关联 API/入口点: `ff_iamf_write_parameter_blocks(const IAMFContext *, AVIOContext *, const AVPacket *, void *)`, which immediately calls the suspected static function `write_parameter_block()`.
- 为什么这样写 harness: The harness allocates one recon-gain `AVIAMFParamDefinition` for the IAMF context and one for packet side data, gives them the same `parameter_id`, sets `element->celement = NULL`, opens an output dynamic AVIO buffer, and calls `ff_iamf_write_parameter_blocks()`. All harness-owned allocations and the output AVIO buffer are freed in cleanup so LSan reports the leaked inner dynamic buffer from the target function only.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T113654Z.stdout.txt) | [stderr](runs/20260603T113654Z.stderr.txt) | [json](runs/20260603T113654Z.run.json) |
| 2 | -6 | ASan, LSan | [stdout](runs/20260603T113723Z.stdout.txt) | [stderr](runs/20260603T113723Z.stderr.txt) | [json](runs/20260603T113723Z.run.json) |
| 3 | -6 | ASan, LSan | [stdout](runs/20260603T113756Z.stdout.txt) | [stderr](runs/20260603T113756Z.stderr.txt) | [json](runs/20260603T113756Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
