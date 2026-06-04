# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:07:15 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-046`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: store to null pointer of type 'u32' (aka 'unsigned int')
- 运行次数: 2
- 原因: the exported API accepts a `u32 *dest_track` output parameter but writes through it at `src/isomedia/isom_write.c:4658` without validating that the caller supplied a non-null pointer. A valid source MP4 and writable destination drive the clone to completion, then `dest_track == NULL` triggers the sanitizer diagnostic in the suspected function.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-046/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-046`
- 文件: `src/isomedia/isom_write.c`
- 函数: `gf_isom_clone_track`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes, /home/kery-qi/yf/gpac/row-validation-output/case-046/pocs/clone_track_null_dest_track.c
- 为什么必须使用 harness: the suspected defect is an exported library API contract issue in an output pointer, and the command-line tools do not expose a natural option to pass a null `dest_track` pointer. A harness is required to exercise that caller-controlled API argument.
- 关联 lib/library: sanitizer-built libgpac at /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- 关联 API/入口点: `gf_isom_clone_track(GF_ISOFile *orig_file, u32 orig_track, GF_ISOFile *dest_file, GF_ISOTrackCloneFlags flags, u32 *dest_track)`
- 为什么这样写 harness: the harness initializes GPAC, opens a valid MP4 from this case's `inputs/`, opens a writable destination MP4, and calls `gf_isom_clone_track(src, 1, dst, 0, NULL)`. This avoids malformed-file setup crashes and reaches the end of the real clone path before testing the null output parameter.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | UBSan | [stdout](runs/20260603T100457Z.stdout.txt) | [stderr](runs/20260603T100457Z.stderr.txt) | [json](runs/20260603T100457Z.run.json) |
| 2 | 1 | UBSan | [stdout](runs/20260603T100516Z.stdout.txt) | [stderr](runs/20260603T100516Z.stderr.txt) | [json](runs/20260603T100516Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
