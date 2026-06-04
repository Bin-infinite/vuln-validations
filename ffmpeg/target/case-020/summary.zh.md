# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:35:56 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-020`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: signed integer overflow: 2147483632 + 32 cannot be represented in type 'int'
- 运行次数: 4
- 原因: `config_input` accepts a valid 16-bit planar line size of 2147483632 bytes, then passes it to `FFALIGN(s->linesize[0], 32)`, whose `int` addition overflows before allocation.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-020/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-020`
- 文件: `libavfilter/vf_w3fdif.c`
- 函数: `config_input`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: Needed because the FFmpeg CLI executable rejects the boundary dimensions in its source/graph input validation before `libavfilter/vf_w3fdif.c::config_input` is reached; direct library graph configuration reaches the vulnerable library function.
- 关联 lib/library: libavfilter static library at /home/kery-qi/yf/ffmpeg/build/libavfilter/libavfilter.a
- 关联 API/入口点: public `avfilter_graph_create_filter`, `avfilter_link`, and `avfilter_graph_config` APIs, configuring `buffer -> w3fdif -> buffersink`.
- 为什么这样写 harness: The harness creates a `GRAY16LE` buffer source with `video_size=1073741816x4`, links it to `w3fdif`, and calls `avfilter_graph_config`. For 16-bit planar input, `av_image_fill_linesizes` returns `s->linesize[0] = 2147483632`, which is below `INT_MAX`; `FFALIGN(..., 32)` then evaluates `2147483632 + 31` in `int` arithmetic and UBSan reports signed overflow at the target line.
- Harness 证据角色: Confirming evidence for this library target.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T113008Z.stdout.txt) | [stderr](runs/20260603T113008Z.stderr.txt) | [json](runs/20260603T113008Z.run.json) |
| 2 | 234 | 无 | [stdout](runs/20260603T113038Z.stdout.txt) | [stderr](runs/20260603T113038Z.stderr.txt) | [json](runs/20260603T113038Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T113310Z.stdout.txt) | [stderr](runs/20260603T113310Z.stderr.txt) | [json](runs/20260603T113310Z.run.json) |
| 4 | -6 | UBSan | [stdout](runs/20260603T113328Z.stdout.txt) | [stderr](runs/20260603T113328Z.stderr.txt) | [json](runs/20260603T113328Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
