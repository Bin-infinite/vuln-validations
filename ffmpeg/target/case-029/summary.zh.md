# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:50:24 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: signed integer overflow: 24 * 89478549 cannot be represented in type 'int'
- 运行次数: 2
- 原因: Two captured runs triggered the same UBSan diagnostic at `src/libavcodec/g723_1_parser.c:40:39`, the multiplication of `frame_size[buf[0] & 3]` by `avctx->ch_layout.nb_channels`.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-029/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-029`
- 文件: `libavcodec/g723_1_parser.c`
- 函数: `g723_1_parse`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: `g723_1_parse` is a static parser callback, so the smallest stable way to reach it is through the exported `ff_g723_1_parser` library descriptor. There is no case-specific executable input format requirement in the row, and the validated code is part of libavcodec parser library behavior.
- 关联 lib/library: FFmpeg libavcodec, `/home/kery-qi/yf/ffmpeg/build/libavcodec/g723_1_parser.o` from the sanitized build
- 关联 API/入口点: `ff_g723_1_parser.parser_parse(AVCodecParserContext *, AVCodecContext *, const uint8_t **, int *, const uint8_t *, int)`
- 为什么这样写 harness: The harness creates minimal `AVCodecParserContext`, `AVCodecContext`, and parser private data, reads a one-byte G.723.1 input, sets `nb_channels` to `INT_MAX / 24 + 64`, and calls the parser callback. It stubs `ff_combine_frame` and `ff_parse_close` only to satisfy unresolved symbols because the integer overflow occurs before `ff_combine_frame` is called.
- Harness 证据角色: confirming evidence

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 134 | UBSan | [stdout](runs/20260603T114752Z.stdout.txt) | [stderr](runs/20260603T114752Z.stderr.txt) | [json](runs/20260603T114752Z.run.json) |
| 2 | 134 | UBSan | [stdout](runs/20260603T114823Z.stdout.txt) | [stderr](runs/20260603T114823Z.stderr.txt) | [json](runs/20260603T114823Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
