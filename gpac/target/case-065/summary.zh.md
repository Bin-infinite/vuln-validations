# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:06:23 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-065`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: store to null pointer of type 'u32' (aka 'unsigned int')
- 运行次数: 3
- 原因: a valid AVC sample description with VUI color fields makes the function write through caller-provided output pointers without null checks; passing `NULL` for `colour_type` reliably triggers UBSan at the suspected source line.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-065/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-065`
- 文件: `src/media_tools/isom_tools.c`
- 函数: `gf_media_get_color_info`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: `/home/kery-qi/yf/gpac/row-validation-output/case-065/pocs/color_info_null_harness.c`
- 为什么必须使用 harness: the vulnerable condition is a null output pointer supplied by a library caller. The packaged executables do not expose a command-line surface to make their built-in call sites pass null pointers.
- 关联 lib/library: GPAC media/isomedia code in `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a`
- 关联 API/入口点: `gf_media_get_color_info(GF_ISOFile *, u32, u32, u32 *, u16 *, u16 *, u16 *, Bool *)`
- 为什么这样写 harness: the harness initializes GPAC, creates a temporary ISO file object, adds a visual track, installs a minimal AVC configuration containing an SPS with VUI color fields, and then calls `gf_media_get_color_info`. In `ok` mode all output pointers are valid and the function returns color data. In `null-colour-type` mode only `colour_type` is null, isolating the suspected defect.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T110302Z.stdout.txt) | [stderr](runs/20260603T110302Z.stderr.txt) | [json](runs/20260603T110302Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T110347Z.stdout.txt) | [stderr](runs/20260603T110347Z.stderr.txt) | [json](runs/20260603T110347Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T110350Z.stdout.txt) | [stderr](runs/20260603T110350Z.stderr.txt) | [json](runs/20260603T110350Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
