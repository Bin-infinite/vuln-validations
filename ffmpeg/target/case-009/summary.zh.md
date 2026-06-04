# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:13:50 UTC
- 输出目录: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-009`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: applying zero offset to null pointer；UBSan: -8.59003e+19 is outside the range of representable values of type 'int'
- 运行次数: 4
- 原因: The sanitizer-built `ffmpeg` executable reaches `v360` through a normal filter graph and aborts reproducibly while computing output height from accepted `w`, `h_fov`, and `v_fov` options.

## 目标信息

- 仓库: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/ffmpeg/build`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-009`
- 文件: `libavfilter/vf_v360.c`
- 函数: `config_output`
- 类型: `Integer Overflow`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T110553Z.stdout.txt) | [stderr](runs/20260603T110553Z.stderr.txt) | [json](runs/20260603T110553Z.run.json) |
| 2 | 0 | 无 | [stdout](runs/20260603T110717Z.stdout.txt) | [stderr](runs/20260603T110717Z.stderr.txt) | [json](runs/20260603T110717Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T111014Z.stdout.txt) | [stderr](runs/20260603T111014Z.stderr.txt) | [json](runs/20260603T111014Z.run.json) |
| 4 | -6 | UBSan | [stdout](runs/20260603T111044Z.stdout.txt) | [stderr](runs/20260603T111044Z.stderr.txt) | [json](runs/20260603T111044Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
