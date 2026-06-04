# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 12:00:39 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-049`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: call to function gf_audio_fmt_parse through pointer to incorrect function type 'unsigned int (*)(const char *)'；UBSan: call to function js_realloc_rt through pointer to incorrect function type 'void *(*)(void *, void *, unsigned long)'；UBSan: null pointer passed as argument 1, which is declared to never be null
- 运行次数: 23
- 原因: `gf_sg_script_to_node_field` stores the result of `JS_ToCString` in `sval` and calls `strcmp(sval, s->buffer)` without checking whether `sval` is `NULL`.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-049/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-049`
- 文件: `src/scenegraph/vrml_js.c`
- 函数: `gf_sg_script_to_node_field`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The real `gpac` executable accepted crafted scene inputs but did not produce a sanitizer finding linked to `gf_sg_script_to_node_field`; the harness was needed to validate the library conversion routine directly.
- 关联 lib/library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a` and source file `src/scenegraph/vrml_js.c`
- 关联 API/入口点: `gf_sg_script_to_node_field(JSContext *, JSValue, GF_FieldInfo *, GF_Node *, GF_JSField *)`
- 为什么这样写 harness: The harness creates a QuickJS context, constructs an `SFString` field whose `buffer` is non-null, passes a failing `JSValue` (`JS_EXCEPTION`) that makes `JS_ToCString` return `NULL`, and calls the target function. This reaches the unchecked `strcmp(sval, s->buffer)` path without unrelated scene loading state.
- Harness 证据角色: confirming evidence

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T101043Z.stdout.txt) | [stderr](runs/20260603T101043Z.stderr.txt) | [json](runs/20260603T101043Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T101141Z.stdout.txt) | [stderr](runs/20260603T101141Z.stderr.txt) | [json](runs/20260603T101141Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T101224Z.stdout.txt) | [stderr](runs/20260603T101224Z.stderr.txt) | [json](runs/20260603T101224Z.run.json) |
| 4 | 1 | UBSan | [stdout](runs/20260603T101303Z.stdout.txt) | [stderr](runs/20260603T101303Z.stderr.txt) | [json](runs/20260603T101303Z.run.json) |
| 5 | 1 | UBSan | [stdout](runs/20260603T101409Z.stdout.txt) | [stderr](runs/20260603T101409Z.stderr.txt) | [json](runs/20260603T101409Z.run.json) |
| 6 | 1 | 无 | [stdout](runs/20260603T101642Z.stdout.txt) | [stderr](runs/20260603T101642Z.stderr.txt) | [json](runs/20260603T101642Z.run.json) |
| 7 | 1 | 无 | [stdout](runs/20260603T101740Z.stdout.txt) | [stderr](runs/20260603T101740Z.stderr.txt) | [json](runs/20260603T101740Z.run.json) |
| 8 | 1 | 无 | [stdout](runs/20260603T101959Z.stdout.txt) | [stderr](runs/20260603T101959Z.stderr.txt) | [json](runs/20260603T101959Z.run.json) |
| 9 | 1 | 无 | [stdout](runs/20260603T102040Z.stdout.txt) | [stderr](runs/20260603T102040Z.stderr.txt) | [json](runs/20260603T102040Z.run.json) |
| 10 | 0 | 无 | [stdout](runs/20260603T102141Z.stdout.txt) | [stderr](runs/20260603T102141Z.stderr.txt) | [json](runs/20260603T102141Z.run.json) |
| 11 | 0 | 无 | [stdout](runs/20260603T102309Z.stdout.txt) | [stderr](runs/20260603T102309Z.stderr.txt) | [json](runs/20260603T102309Z.run.json) |
| 12 | 0 | 无 | [stdout](runs/20260603T102337Z.stdout.txt) | [stderr](runs/20260603T102337Z.stderr.txt) | [json](runs/20260603T102337Z.run.json) |
| 13 | 0 | 无 | [stdout](runs/20260603T102605Z.stdout.txt) | [stderr](runs/20260603T102605Z.stderr.txt) | [json](runs/20260603T102605Z.run.json) |
| 14 | -6 | UBSan | [stdout](runs/20260603T115010Z.stdout.txt) | [stderr](runs/20260603T115010Z.stderr.txt) | [json](runs/20260603T115010Z.run.json) |
| 15 | 1 | UBSan | [stdout](runs/20260603T115042Z.stdout.txt) | [stderr](runs/20260603T115042Z.stderr.txt) | [json](runs/20260603T115042Z.run.json) |
| 16 | 0 | 无 | [stdout](runs/20260603T115225Z.stdout.txt) | [stderr](runs/20260603T115225Z.stderr.txt) | [json](runs/20260603T115225Z.run.json) |
| 17 | 0 | 无 | [stdout](runs/20260603T115330Z.stdout.txt) | [stderr](runs/20260603T115330Z.stderr.txt) | [json](runs/20260603T115330Z.run.json) |
| 18 | 1 | 无 | [stdout](runs/20260603T115457Z.stdout.txt) | [stderr](runs/20260603T115457Z.stderr.txt) | [json](runs/20260603T115457Z.run.json) |
| 19 | -6 | UBSan | [stdout](runs/20260603T115618Z.stdout.txt) | [stderr](runs/20260603T115618Z.stderr.txt) | [json](runs/20260603T115618Z.run.json) |
| 20 | 1 | UBSan | [stdout](runs/20260603T115649Z.stdout.txt) | [stderr](runs/20260603T115649Z.stderr.txt) | [json](runs/20260603T115649Z.run.json) |
| 21 | 0 | UBSan | [stdout](runs/20260603T115755Z.stdout.txt) | [stderr](runs/20260603T115755Z.stderr.txt) | [json](runs/20260603T115755Z.run.json) |
| 22 | 0 | UBSan | [stdout](runs/20260603T115841Z.stdout.txt) | [stderr](runs/20260603T115841Z.stderr.txt) | [json](runs/20260603T115841Z.run.json) |
| 23 | 0 | UBSan | [stdout](runs/20260603T115853Z.stdout.txt) | [stderr](runs/20260603T115853Z.stderr.txt) | [json](runs/20260603T115853Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
