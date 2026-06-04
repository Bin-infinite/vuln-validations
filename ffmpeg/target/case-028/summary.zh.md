# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:48:10 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-028`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: signed integer overflow: 119304648 * 18 cannot be represented in type 'int'
- 运行次数: 2
- 原因: The harness reaches the ADX parser fallback path with no ADX header and an oversized `AVCodecContext.ch_layout.nb_channels`. UBSan reports that `119304648 * 18` overflows `int` at `src/libavcodec/adx_parser.c:78`, inside the suspected function.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-028/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-028`
- 文件: `libavcodec/adx_parser.c`
- 函数: `adx_parse`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The target code is a library parser, not executable-only code. The vulnerable `adx_parse` function is `static`, so the harness reaches it through the exported `ff_adx_parser` descriptor and the parser callback shape used by `libavcodec`.
- 关联 lib/library: FFmpeg `libavcodec`, specifically `libavcodec/adx_parser.c`
- 关联 API/入口点: `ff_adx_parser.parser_parse`, with `AVCodecParserContext` and `AVCodecContext` fields matching the ADX parser's normal callback contract
- 为什么这样写 harness: The harness creates a zeroed parser context and codec context, assigns `AV_CODEC_ID_ADPCM_ADX`, leaves the input byte as non-header data so `s->header_size` remains zero, then sets `avctx->ch_layout.nb_channels` to `INT_MAX / 18 + 1`. That drives line 78, `s->block_size = avctx->ch_layout.nb_channels * BLOCK_SIZE`, with `BLOCK_SIZE == 18`.
- Harness 证据角色: confirming evidence

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 134 | UBSan | [stdout](runs/20260603T114536Z.stdout.txt) | [stderr](runs/20260603T114536Z.stderr.txt) | [json](runs/20260603T114536Z.run.json) |
| 2 | 134 | UBSan | [stdout](runs/20260603T114552Z.stdout.txt) | [stderr](runs/20260603T114552Z.stderr.txt) | [json](runs/20260603T114552Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
