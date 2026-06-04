# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:39:24 UTC
- 输出目录: `/home/kery-qi/yf/openjpeg/row-validation-output/case-008`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: call to function opj_j2k_setup_decoder through pointer to incorrect function type 'void (*)(void *, struct opj_dparameters *)'；UBSan: call to function opj_j2k_read_header through pointer to incorrect function type 'int (*)(struct opj_stream_private *, void *, struct opj_image **, struct opj_event_mgr *)'；UBSan: call to function opj_j2k_get_tile through pointer to incorrect function type 'int (*)(void *, struct opj_stream_private *, struct opj_image *, struct opj_event_mgr *, unsigned int)'；UBSan: signed integer overflow: 0 - -2147483648 cannot be represented in type 'OPJ_INT32' (aka 'int')
- 运行次数: 5
- 原因: The sanitizer-built `opj_decompress` executable reaches `src/lib/openjp2/j2k.c:12497` through `opj_get_decoded_tile(..., tile_index=1)` and reports signed integer overflow in the suspected function on repeated runs.

## 目标信息

- 仓库: `/home/kery-qi/yf/openjpeg`
- Commit: `6c4a29b00211eb0430fa0e5e890f1ce5c80f409f`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/openjpeg/build/bin`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/openjpeg/row-validation-output/case-008/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-008`
- 文件: `src/lib/openjp2/j2k.c`
- 函数: `opj_j2k_get_tile`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T173522Z.stdout.txt) | [stderr](runs/20260603T173522Z.stderr.txt) | [json](runs/20260603T173522Z.run.json) |
| 2 | 1 | UBSan | [stdout](runs/20260603T173606Z.stdout.txt) | [stderr](runs/20260603T173606Z.stderr.txt) | [json](runs/20260603T173606Z.run.json) |
| 3 | 1 | UBSan | [stdout](runs/20260603T173726Z.stdout.txt) | [stderr](runs/20260603T173726Z.stderr.txt) | [json](runs/20260603T173726Z.run.json) |
| 4 | 1 | UBSan | [stdout](runs/20260603T173749Z.stdout.txt) | [stderr](runs/20260603T173749Z.stderr.txt) | [json](runs/20260603T173749Z.run.json) |
| 5 | 1 | UBSan | [stdout](runs/20260603T173752Z.stdout.txt) | [stderr](runs/20260603T173752Z.stderr.txt) | [json](runs/20260603T173752Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
