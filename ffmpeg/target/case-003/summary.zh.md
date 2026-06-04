# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:51:41 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-003`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: signed integer overflow: -2147483648 - 1900 cannot be represented in type 'int'
- 运行次数: 2
- 原因: A crafted existing HLS playlist parsed by the sanitizer-built `ffmpeg` executable with `-hls_flags append_list` triggers `y - 1900` in `libavformat/hlsenc.c:1266` with `y == INT_MIN`.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-003/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-003`
- 文件: `libavformat/hlsenc.c`
- 函数: `parse_playlist`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 134 | UBSan | [stdout](runs/20260603T104834Z.stdout.txt) | [stderr](runs/20260603T104834Z.stderr.txt) | [json](runs/20260603T104834Z.run.json) |
| 2 | 134 | UBSan | [stdout](runs/20260603T104910Z.stdout.txt) | [stderr](runs/20260603T104910Z.stderr.txt) | [json](runs/20260603T104910Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
