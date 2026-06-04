# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 09:59:46 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-043`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: ASan: heap-buffer-overflow，确认触发点为 `src/filters/reframe_amr.c:457` 的 `amrdmx_process`；一次较早的 UBSan 运行发生在 `src/filters/in_file.c`，不作为确认依据
- 运行次数: 5
- 原因: A sanitizer-built `gpac` executable run with a short AMR file packet reaches `src/filters/reframe_amr.c:457`, reading past the injected packet buffer after `remain` is decremented by the AMR magic offset without first checking the packet length.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-043`
- 文件: `src/filters/reframe_amr.c`
- 函数: `amrdmx_process`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T095333Z.stdout.txt) | [stderr](runs/20260603T095333Z.stderr.txt) | [json](runs/20260603T095333Z.run.json) |
| 2 | 0 | 无 | [stdout](runs/20260603T095413Z.stdout.txt) | [stderr](runs/20260603T095413Z.stderr.txt) | [json](runs/20260603T095413Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T095541Z.stdout.txt) | [stderr](runs/20260603T095541Z.stderr.txt) | [json](runs/20260603T095541Z.run.json) |
| 4 | -6 | ASan | [stdout](runs/20260603T095632Z.stdout.txt) | [stderr](runs/20260603T095632Z.stderr.txt) | [json](runs/20260603T095632Z.run.json) |
| 5 | -6 | ASan | [stdout](runs/20260603T095742Z.stdout.txt) | [stderr](runs/20260603T095742Z.stderr.txt) | [json](runs/20260603T095742Z.run.json) |

确认依据为第 4、5 次运行，二者均通过 sanitizer-built `gpac` 可执行文件触发 ASan heap-buffer-overflow，并且栈顶指向目标函数 `amrdmx_process`。第 3 次运行的 UBSan 报告发生在 `in_file.c` 初始化路径，已在英文报告中标记为非确认依据。

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
