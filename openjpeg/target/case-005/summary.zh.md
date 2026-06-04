# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:37:32 UTC
- 输出目录: `/home/kery-qi/yf/openjpeg/row-validation-output/case-005`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: ASan: stack-buffer-overflow
- 运行次数: 3
- 原因: The sanitizer-built `opj_decompress` executable reproducibly reports a stack write past the fixed 50-byte `outformat` buffer when `-OutFor` receives a 128-byte argument.

## 目标信息

- 仓库: `/home/kery-qi/yf/openjpeg`
- Commit: `6c4a29b00211eb0430fa0e5e890f1ce5c80f409f`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/openjpeg/build/bin/opj_decompress`
- 二进制 SHA-256: `80c40c53e9f7d1eee58e402901ba44848a07e073b0facfe73535d52c6712bc7c`
- 记录来源: `/home/kery-qi/yf/openjpeg/row-validation-output/case-005/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-005`
- 文件: `src/bin/jp2/opj_decompress.c`
- 函数: `parse_cmdline_decoder`
- 类型: `Buffer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | 无 | [stdout](runs/20260603T173439Z.stdout.txt) | [stderr](runs/20260603T173439Z.stderr.txt) | [json](runs/20260603T173439Z.run.json) |
| 2 | -6 | ASan | [stdout](runs/20260603T173527Z.stdout.txt) | [stderr](runs/20260603T173527Z.stderr.txt) | [json](runs/20260603T173527Z.run.json) |
| 3 | -6 | ASan | [stdout](runs/20260603T173546Z.stdout.txt) | [stderr](runs/20260603T173546Z.stderr.txt) | [json](runs/20260603T173546Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
