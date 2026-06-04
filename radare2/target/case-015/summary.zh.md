# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:14:11 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-015`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: ASan: heap-buffer-overflow
- 运行次数: 3
- 原因: A 6-byte `LineNumberTable` attribute buffer reaches `shlr/java/class.c:3761`, where the function reads `buffer[6]` and `buffer[7]` without first requiring `sz >= 8`.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-015`
- 文件: `shlr/java/class.c`
- 函数: `r_bin_java_line_number_table_attr_new`
- 类型: `Out-of-bounds Read`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The function depends on Java parser global state for constant-pool name resolution. The harness initializes that state with a minimal in-memory class containing the `LineNumberTable` UTF-8 constant, then calls the target parser with an exact 6-byte heap allocation to expose the API boundary read.
- 关联 lib/library: `/home/kery-qi/yf/radare2/build/shlr/libr2java.a`
- 关联 API/入口点: `r_bin_java_line_number_table_attr_new(RBinJavaObj *bin, ut8 *buf, ut64 sz, ut64 buf_offset)`
- 为什么这样写 harness: The harness avoids unrelated CLI parser copying and allocation behavior. It supplies a valid attribute header but no bytes for `line_number_table_length`, matching the shortest buffer accepted by the target's `if (sz < 6)` guard.
- Harness 证据角色: confirming evidence.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 127 | 无 | [stdout](runs/20260603T171051Z.stdout.txt) | [stderr](runs/20260603T171051Z.stderr.txt) | [json](runs/20260603T171051Z.run.json) |
| 2 | 134 | ASan | [stdout](runs/20260603T171136Z.stdout.txt) | [stderr](runs/20260603T171136Z.stderr.txt) | [json](runs/20260603T171136Z.run.json) |
| 3 | 134 | ASan | [stdout](runs/20260603T171153Z.stdout.txt) | [stderr](runs/20260603T171153Z.stderr.txt) | [json](runs/20260603T171153Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
