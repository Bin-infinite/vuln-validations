# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:52:21 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-061`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: 确认性 harness 运行触发 `UBSan: store to null pointer of type 'Fixed' (aka 'float')`，位置为 `src/scenegraph/svg_attributes.c:2968`，调用栈包含 `svg_parse_strokedasharray` 和 `gf_svg_parse_attribute`。
- 运行次数: 9（其中 2 次为确认性 harness 复现；早期 MP4Box 运行命中无关 UBSan，未作为确认依据）
- 原因: `vals->vals = gf_malloc(sizeof(Fixed) * vals->count)` 的返回值未检查，随后执行 `vals->vals[i] = f->value`，在分配失败时形成空指针写入。

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-061/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-061`
- 文件: `src/scenegraph/svg_attributes.c`
- 函数: `svg_parse_strokedasharray`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: 目标函数是 `libgpac` 内的静态解析辅助函数，可通过导出的 `gf_svg_parse_attribute` API 到达；公开可执行文件 `MP4Box` 的 SVG 导入路径会先在 `src/filter_core/filter_props.c` 触发无关且不可恢复的 UBSan，因此无法作为本 case 的确认路径。
- 关联 lib/library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- 关联 API/入口点: `gf_svg_parse_attribute(NULL, &info, "1", 0)`，其中 `info.fieldType = SVG_StrokeDashArray_datatype`，`info.far_ptr` 指向 `SVG_StrokeDashArray`。
- 为什么这样写 harness: harness 提供最小 stroke dash array 值，并用 preload shim 在解析开始后的第 4 次 GPAC 分配失败，精确对应 `svg_parse_strokedasharray` 中的 `vals->vals` 分配。
- Harness 证据角色: 确认性证据。

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T103958Z.stdout.txt) | [stderr](runs/20260603T103958Z.stderr.txt) | [json](runs/20260603T103958Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T104003Z.stdout.txt) | [stderr](runs/20260603T104003Z.stderr.txt) | [json](runs/20260603T104003Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T104047Z.stdout.txt) | [stderr](runs/20260603T104047Z.stderr.txt) | [json](runs/20260603T104047Z.run.json) |
| 4 | -6 | UBSan | [stdout](runs/20260603T104142Z.stdout.txt) | [stderr](runs/20260603T104142Z.stderr.txt) | [json](runs/20260603T104142Z.run.json) |
| 5 | -6 | UBSan | [stdout](runs/20260603T104147Z.stdout.txt) | [stderr](runs/20260603T104147Z.stderr.txt) | [json](runs/20260603T104147Z.run.json) |
| 6 | 0 | 无 | [stdout](runs/20260603T104434Z.stdout.txt) | [stderr](runs/20260603T104434Z.stderr.txt) | [json](runs/20260603T104434Z.run.json) |
| 7 | 0 | 无 | [stdout](runs/20260603T104553Z.stdout.txt) | [stderr](runs/20260603T104553Z.stderr.txt) | [json](runs/20260603T104553Z.run.json) |
| 8 | -6 | UBSan | [stdout](runs/20260603T104655Z.stdout.txt) | [stderr](runs/20260603T104655Z.stderr.txt) | [json](runs/20260603T104655Z.run.json) |
| 9 | -6 | UBSan | [stdout](runs/20260603T104836Z.stdout.txt) | [stderr](runs/20260603T104836Z.stderr.txt) | [json](runs/20260603T104836Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
