# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:01:33 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-044`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: member access within null pointer of type 'GF_HintMediaHeaderBox'
- 运行次数: 2
- 原因: The crafted local MP4 has a hint track whose `minf` lacks `hmhd`/`nmhd`; `IsHintTrack` accepts this state, then `gf_isom_setup_hint_track` dereferences the null `InfoHeader` at `src/isomedia/hint_track.c:120`.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-044/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-044`
- 文件: `src/isomedia/hint_track.c`
- 函数: `gf_isom_setup_hint_track`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The normal `MP4Box -hint` path creates a new hint track with an `hmhd` box through `gf_isom_new_track`, so it does not expose the malformed parsed-library state needed to test the exported setup API with a missing `InfoHeader`.
- 关联 lib/library: sanitizer-built libgpac shared library at `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- 关联 API/入口点: `gf_isom_open(..., GF_ISOM_OPEN_EDIT, ...)`, `gf_isom_get_track_count`, `gf_isom_get_media_type`, and confirming call `gf_isom_setup_hint_track(file, hint_track, GF_ISOM_HINT_RTP)`
- 为什么这样写 harness: The harness opens a local malformed MP4 in edit mode, finds the parsed hint track by media type, then calls the public setup API exactly once. The input generator creates valid top-level ISO boxes with one hint track whose `minf` contains `dinf` and `stbl` but intentionally omits the media header box.
- Harness 证据角色: confirming evidence; both captured PoC runs are from this harness linked against the sanitizer-built target library.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T095819Z.stdout.txt) | [stderr](runs/20260603T095819Z.stderr.txt) | [json](runs/20260603T095819Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T095841Z.stdout.txt) | [stderr](runs/20260603T095841Z.stderr.txt) | [json](runs/20260603T095841Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
