# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 03:34:13 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-014`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: null pointer passed as argument 1, which is declared to never be null；ASan: SEGV
- 运行次数: 8
- 原因: The sanitizer-built `gpac` executable reaches the target function through a documented `fin:pck` packet-injection filter graph. A packet with size 1 and a NULL data pointer makes `amrdmx_process` assign `start = data` and call `strnicmp(start, "#!AMR\n", 6)` while `start` is NULL.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-014/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-014`
- 文件: `src/filters/reframe_amr.c`
- 函数: `amrdmx_process`
- 类型: `Null Pointer Dereference`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T032821Z.stdout.txt) | [stderr](runs/20260603T032821Z.stderr.txt) | [json](runs/20260603T032821Z.run.json) |
| 2 | 0 | 无 | [stdout](runs/20260603T032822Z.stdout.txt) | [stderr](runs/20260603T032822Z.stderr.txt) | [json](runs/20260603T032822Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T032936Z.stdout.txt) | [stderr](runs/20260603T032936Z.stderr.txt) | [json](runs/20260603T032936Z.run.json) |
| 4 | -6 | UBSan | [stdout](runs/20260603T033012Z.stdout.txt) | [stderr](runs/20260603T033012Z.stderr.txt) | [json](runs/20260603T033012Z.run.json) |
| 5 | -6 | UBSan | [stdout](runs/20260603T033059Z.stdout.txt) | [stderr](runs/20260603T033059Z.stderr.txt) | [json](runs/20260603T033059Z.run.json) |
| 6 | -6 | ASan | [stdout](runs/20260603T033120Z.stdout.txt) | [stderr](runs/20260603T033120Z.stderr.txt) | [json](runs/20260603T033120Z.run.json) |
| 7 | -6 | ASan | [stdout](runs/20260603T033121Z.stdout.txt) | [stderr](runs/20260603T033121Z.stderr.txt) | [json](runs/20260603T033121Z.run.json) |
| 8 | -6 | UBSan | [stdout](runs/20260603T033148Z.stdout.txt) | [stderr](runs/20260603T033148Z.stderr.txt) | [json](runs/20260603T033148Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
