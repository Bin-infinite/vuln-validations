# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 09:37:06 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-024`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: member access within null pointer of type 'AVC_PPS'
- 运行次数: 4
- 原因: A crafted MP4 with an explicit SVC configuration and a malformed SVC slice was imported with sanitizer-built `MP4Box`. The diagnostic points directly to `gf_media_split_svc` at `src/media_tools/isom_tools.c:1881`, where `avc_state->s_info.pps` is dereferenced without checking that the SVC slice parser populated it.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-024/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-024`
- 文件: `src/media_tools/isom_tools.c`
- 函数: `gf_media_split_svc`
- 类型: `Null Pointer Dereference`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 0 | 无 | [stdout](runs/20260603T093050Z.stdout.txt) | [stderr](runs/20260603T093050Z.stderr.txt) | [json](runs/20260603T093050Z.run.json) |
| 2 | 1 | 无 | [stdout](runs/20260603T093248Z.stdout.txt) | [stderr](runs/20260603T093248Z.stderr.txt) | [json](runs/20260603T093248Z.run.json) |
| 3 | -6 | UBSan | [stdout](runs/20260603T093416Z.stdout.txt) | [stderr](runs/20260603T093416Z.stderr.txt) | [json](runs/20260603T093416Z.run.json) |
| 4 | -6 | UBSan | [stdout](runs/20260603T093442Z.stdout.txt) | [stderr](runs/20260603T093442Z.stderr.txt) | [json](runs/20260603T093442Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
