# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 09:59:32 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-042`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: 目标 case 的确认依据是 ASan `heap-buffer-overflow`，栈指向 `src/filters/mux_gsf.c:264` 的 `gsfmx_send_packets`；一次早期 `fin:pck` 尝试触发了 `src/filters/in_file.c` 中的无关 UBSan，未作为本 case 的确认依据。
- 运行次数: 5
- 原因: Running the sanitizer-built `gpac` executable with a real file input and `gsfmx:mpck=1` reproducibly drives `ctx->mpck - hdr_size` to wrap as an unsigned 32-bit value. The wrapped `to_write` reaches `memcpy` in `src/filters/mux_gsf.c:264`, producing a huge out-of-bounds read.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-042`
- 文件: `src/filters/mux_gsf.c`
- 函数: `gsfmx_send_packets`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

确认 PoC 使用 sanitizer 构建的 `gpac` 可执行文件和真实本地输入文件，参数为 `gsfmx:ext=bin:mpck=1`。第 3、4、5 次运行均复现 ASan 报告，核心信息为 `READ of size 4294967289`，栈帧包含 `gsfmx_send_packets /home/kery-qi/yf/gpac/src/filters/mux_gsf.c:264:3`。这与 `ctx->mpck - hdr_size` 的 32 位无符号下溢后进入 `memcpy` 的路径一致。

第 1 次运行是早期 `fin:pck` 探索，触发点在 `src/filters/in_file.c`，与本 case 无关。第 2 次运行是 `mpck=0` 的正常 smoke run，无 sanitizer 报告。

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T095426Z.stdout.txt) | [stderr](runs/20260603T095426Z.stderr.txt) | [json](runs/20260603T095426Z.run.json) |
| 2 | 0 | 无 | [stdout](runs/20260603T095532Z.stdout.txt) | [stderr](runs/20260603T095532Z.stderr.txt) | [json](runs/20260603T095532Z.run.json) |
| 3 | -6 | ASan | [stdout](runs/20260603T095616Z.stdout.txt) | [stderr](runs/20260603T095616Z.stderr.txt) | [json](runs/20260603T095616Z.run.json) |
| 4 | -6 | ASan | [stdout](runs/20260603T095708Z.stdout.txt) | [stderr](runs/20260603T095708Z.stderr.txt) | [json](runs/20260603T095708Z.run.json) |
| 5 | -6 | ASan | [stdout](runs/20260603T095713Z.stdout.txt) | [stderr](runs/20260603T095713Z.stderr.txt) | [json](runs/20260603T095713Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
