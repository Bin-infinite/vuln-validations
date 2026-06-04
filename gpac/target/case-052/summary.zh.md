# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:22:53 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-052`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: ASan: heap-buffer-overflow
- 运行次数: 4
- 原因: A public-API harness constructs a dynamic write bitstream with a declared size of `2^32 + 1`; the constructor truncates the allocation size to one byte while preserving the 64-bit logical size, and `gf_bs_write_data` then writes 16 bytes through the undersized allocation.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-052/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-052`
- 文件: `src/utils/bitstream.c`
- 函数: `gf_bs_write_data`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The vulnerable code is a library routine that requires a caller-created `GF_BitStream`; no executable-level input surface was identified for directly controlling this exact oversized `BufferSize` boundary.
- 关联 lib/library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- 关联 API/入口点: `gf_bs_new(NULL, declared_size, GF_BITSTREAM_WRITE)` followed by `gf_bs_write_data(bs, payload, sizeof(payload))`
- 为什么这样写 harness: The harness uses only public bitstream APIs, chooses `declared_size = 2^32 + 1` to trigger the `u64` to `u32` allocation-size truncation in `gf_bs_new`, then writes 16 bytes so `gf_bs_write_data` reaches the aligned dynamic-buffer `memcpy` without reallocating.
- Harness 证据角色: confirming evidence

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | 无 | [stdout](runs/20260603T101804Z.stdout.txt) | [stderr](runs/20260603T101804Z.stderr.txt) | [json](runs/20260603T101804Z.run.json) |
| 2 | 0 | 无 | [stdout](runs/20260603T101922Z.stdout.txt) | [stderr](runs/20260603T101922Z.stderr.txt) | [json](runs/20260603T101922Z.run.json) |
| 3 | 134 | ASan | [stdout](runs/20260603T101955Z.stdout.txt) | [stderr](runs/20260603T101955Z.stderr.txt) | [json](runs/20260603T101955Z.run.json) |
| 4 | 134 | ASan | [stdout](runs/20260603T102015Z.stdout.txt) | [stderr](runs/20260603T102015Z.stderr.txt) | [json](runs/20260603T102015Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
