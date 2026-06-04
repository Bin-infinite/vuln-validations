# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:28:42 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-056`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: shift exponent 32 is too large for 32-bit type 'int'
- 运行次数: 2
- 原因: A library harness calling the sanitizer-built `Q_EncCoordOnUnitSphere` object with `NbBits=33` reproducibly reaches `Q_Quantize(..., NbBits-1, ...)`, where `1 << 32` is evaluated.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-056/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-056`
- 文件: `src/bifs/quantize.c`
- 函数: `Q_EncCoordOnUnitSphere`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The suspected function is an internal BIFS quantization routine, not a standalone executable input parser, and the provided target path is a sanitizer build directory rather than a single executable entrypoint for this internal routine.
- 关联 lib/library: GPAC `libgpac`, specifically `/home/kery-qi/yf/gpac/build/sanitizer/src/bifs/quantize.o` and `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`.
- 关联 API/入口点: direct internal entrypoint `Q_EncCoordOnUnitSphere(GF_BifsEncoder *, GF_BitStream *, u32, u32, Fixed *)`, using public `gf_bs_new`/`gf_bs_del` bitstream setup.
- 为什么这样写 harness: The harness creates a write bitstream, passes fixed-point unit-sphere coordinates, sets `NbComp=3`, and supplies `NbBits=33` to force the vulnerable `NbBits-1 == 32` path reached from `Q_EncCoordOnUnitSphere` into `Q_Quantize`.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | UBSan | [stdout](runs/20260603T102604Z.stdout.txt) | [stderr](runs/20260603T102604Z.stderr.txt) | [json](runs/20260603T102604Z.run.json) |
| 2 | 1 | UBSan | [stdout](runs/20260603T102615Z.stdout.txt) | [stderr](runs/20260603T102615Z.stderr.txt) | [json](runs/20260603T102615Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
