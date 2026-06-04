# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:27:15 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-027`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'
- 运行次数: 2
- 原因: Two captured runs of a harness linked to the sanitized `libr_util.so` reached `libr/util/str.c:870` and UBSan reported `2147483647 + 1` overflowing `int`.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-027`
- 文件: `libr/util/str.c`
- 函数: `r_str_append`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The suspected function is a library API rather than a standalone parser or executable-only code path, so validation requires a small caller that links against the sanitized utility library and supplies controlled string lengths.
- 关联 lib/library: `/home/kery-qi/yf/radare2/build/libr/util/libr_util.so.6.0.0` (`libr/util`)
- 关联 API/入口点: `r_str_append(char *ptr, const char *string)`
- 为什么这样写 harness: The harness allocates a normal heap prefix string, then maps a read-only virtual string of length `INT_MAX` using repeated page mappings. This drives the real `strlen` calls in `r_str_append` to set `slen` to `2147483647` and `plen` to `1` without allocating 2 GiB of physical memory.
- Harness 证据角色: confirming evidence; both sanitizer-detected runs execute the harness linked to the sanitized `libr_util.so`.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | UBSan | [stdout](runs/20260603T172521Z.stdout.txt) | [stderr](runs/20260603T172521Z.stderr.txt) | [json](runs/20260603T172521Z.run.json) |
| 2 | 1 | UBSan | [stdout](runs/20260603T172537Z.stdout.txt) | [stderr](runs/20260603T172537Z.stderr.txt) | [json](runs/20260603T172537Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
