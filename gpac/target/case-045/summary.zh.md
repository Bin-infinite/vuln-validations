# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:14:18 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-045`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: member access within null pointer of type 'struct __tag_media_box'
- 运行次数: 2
- 原因: a crafted local MP4 with an external track (`extk`/`extl`) is opened through public libgpac parsing, then the public `gf_isom_release_segment` API dereferences `trak->Media` without checking that the external track has no media box.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-045/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-045`
- 文件: `src/isomedia/isom_read.c`
- 函数: `gf_isom_release_segment`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: /home/kery-qi/yf/gpac/row-validation-output/case-045/pocs/release_segment_null.c
- 为什么必须使用 harness: the requested target is library code. The harness provides the smallest stable public-API sequence that opens a crafted local MP4 and calls the exported release API.
- 关联 lib/library: libgpac, /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- 关联 API/入口点: `gf_isom_open(argv[1], GF_ISOM_OPEN_READ, NULL)` followed by `gf_isom_release_segment(movie, GF_TRUE)`.
- 为什么这样写 harness: the generated MP4 contains `moov/mvex` and an external track (`extk` with `tkhd` and `extl`). GPAC parses this as a fragmented movie with a track that has `Media == NULL`; `gf_isom_release_segment` then iterates the track list and dereferences `trak->Media->information`.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T101207Z.stdout.txt) | [stderr](runs/20260603T101207Z.stderr.txt) | [json](runs/20260603T101207Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T101228Z.stdout.txt) | [stderr](runs/20260603T101228Z.stderr.txt) | [json](runs/20260603T101228Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
