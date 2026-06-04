# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:34:18 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-031`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: call to function sdb_hash through pointer to incorrect function type 'unsigned int (*)(const void *)'；UBSan: call to function sdbkv_fini through pointer to incorrect function type 'void (*)(struct ht_pp_kv *)'；UBSan: call to function lang_c_init through pointer to incorrect function type 'bool (*)(struct r_lang_session_t *)'；UBSan: call to function sdb_strdup through pointer to incorrect function type 'void *(*)(const void *)'
- 运行次数: 2
- 原因: Running the sanitizer-built radare2 executable with the `pb 0x10000000` print command reaches `cmd_print`, computes `len * 8` in a signed `int`, and UBSan reports that `268435456 * 8` cannot be represented.

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-031`
- 文件: `libr/core/cmd_print.inc.c`
- 函数: `cmd_print`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | ASan, UBSan | [stdout](runs/20260603T173133Z.stdout.txt) | [stderr](runs/20260603T173133Z.stderr.txt) | [json](runs/20260603T173133Z.run.json) |
| 2 | 0 | ASan, UBSan | [stdout](runs/20260603T173203Z.stdout.txt) | [stderr](runs/20260603T173203Z.stderr.txt) | [json](runs/20260603T173203Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
