# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 09:28:45 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-023`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: ASan: heap-buffer-overflow
- 运行次数: 2
- 原因: A crafted ISO BMFF file with an extended-size `extl` box leaves `ptr->size == 0xffffffff` for the location string. `extl_box_read` truncates that 64-bit size to `u32`, allocates `name_size + 1`, which wraps to a 1-byte allocation under this allocator, then reads `name_size` bytes into that buffer. Running the sanitizer-built `MP4Box` executable reproduces an ASan write overflow in the suspected function.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-023/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-023`
- 文件: `src/isomedia/box_code_base.c`
- 函数: `extl_box_read`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | ASan | [stdout](runs/20260603T092458Z.stdout.txt) | [stderr](runs/20260603T092458Z.stderr.txt) | [json](runs/20260603T092458Z.run.json) |
| 2 | -6 | ASan | [stdout](runs/20260603T092523Z.stdout.txt) | [stderr](runs/20260603T092523Z.stderr.txt) | [json](runs/20260603T092523Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
