# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 08:32:42 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-037`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: shift exponent 32 is too large for 32-bit type 'int'
- 运行次数: 9
- 原因: A library harness linked to the sanitizer-built `libgpac.so` calls the actual instrumented `av1_read_ns` helper with `n = 4294967295`. Two fresh validator-captured runs reproducibly abort in UBSan at `src/media_tools/av_parsers.c:1540` on `1 << w`, where `w` is 32.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-037`
- 文件: `src/media_tools/av_parsers.c`
- 函数: `av1_read_ns`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 141 | 无 | [stdout](runs/20260603T035849Z.stdout.txt) | [stderr](runs/20260603T035849Z.stderr.txt) | [json](runs/20260603T035849Z.run.json) |
| 2 | 1 | 无 | [stdout](runs/20260603T035929Z.stdout.txt) | [stderr](runs/20260603T035929Z.stderr.txt) | [json](runs/20260603T035929Z.run.json) |
| 3 | 1 | 无 | [stdout](runs/20260603T035930Z.stdout.txt) | [stderr](runs/20260603T035930Z.stderr.txt) | [json](runs/20260603T035930Z.run.json) |
| 4 | 0 | 无 | [stdout](runs/20260603T040044Z.stdout.txt) | [stderr](runs/20260603T040044Z.stderr.txt) | [json](runs/20260603T040044Z.run.json) |
| 5 | 0 | 无 | [stdout](runs/20260603T040045Z.stdout.txt) | [stderr](runs/20260603T040045Z.stderr.txt) | [json](runs/20260603T040045Z.run.json) |
| 6 | -6 | UBSan | [stdout](runs/20260603T040114Z.stdout.txt) | [stderr](runs/20260603T040114Z.stderr.txt) | [json](runs/20260603T040114Z.run.json) |
| 7 | -6 | UBSan | [stdout](runs/20260603T040144Z.stdout.txt) | [stderr](runs/20260603T040144Z.stderr.txt) | [json](runs/20260603T040144Z.run.json) |
| 8 | -6 | UBSan | [stdout](runs/20260603T082927Z.stdout.txt) | [stderr](runs/20260603T082927Z.stderr.txt) | [json](runs/20260603T082927Z.run.json) |
| 9 | -6 | UBSan | [stdout](runs/20260603T082948Z.stdout.txt) | [stderr](runs/20260603T082948Z.stderr.txt) | [json](runs/20260603T082948Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
