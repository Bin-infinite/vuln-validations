# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:32:14 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-029`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: ASan；ASan: requested
- 运行次数: 4
- 原因: The harness drives `r_str_word_get0set` with `stralen == INT_MAX` and a two-byte replacement string. The function computes a wrapped signed `int nlen`, passes `nlen + 2` to `malloc`, and ASan reports the resulting impossible allocation with a stack frame at `libr/util/str.c:452`.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/radare2/row-validation-output/case-029/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-029`
- 文件: `libr/util/str.c`
- 函数: `r_str_word_get0set`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The vulnerable function is a library routine rather than a standalone executable input parser. A direct harness is the smallest reliable way to exercise the exported `libr_util` API with boundary-sized `stralen` operands.
- 关联 lib/library: `libr_util` shared library at `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0`
- 关联 API/入口点: `r_str_word_get0set(char *stra, int stralen, int idx, const char *newstr, int *newlen)`
- 为什么这样写 harness: The harness allocates a two-byte tokenized string containing two NUL bytes, passes index 0 so `p` resolves to `stra`, sets `stralen` to `INT_MAX`, and uses `"AA"` as `newstr`. This makes `blen` become `INT_MAX - 1` and makes `nlen` wrap through the `int` assignment before `malloc(nlen + 2)`.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | 无 | [stdout](runs/20260603T172812Z.stdout.txt) | [stderr](runs/20260603T172812Z.stderr.txt) | [json](runs/20260603T172812Z.run.json) |
| 2 | 0 | ASan | [stdout](runs/20260603T172855Z.stdout.txt) | [stderr](runs/20260603T172855Z.stderr.txt) | [json](runs/20260603T172855Z.run.json) |
| 3 | -6 | ASan | [stdout](runs/20260603T172926Z.stdout.txt) | [stderr](runs/20260603T172926Z.stderr.txt) | [json](runs/20260603T172926Z.run.json) |
| 4 | -6 | ASan | [stdout](runs/20260603T172954Z.stdout.txt) | [stderr](runs/20260603T172954Z.stderr.txt) | [json](runs/20260603T172954Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
