# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 03:13:34 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-007`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `executable-poc`
- Sanitizer 证据: UBSan: member access within null pointer of type 'GF_VPConfig'
- 运行次数: 2
- 原因: A sanitizer-built `gpac` executable run reaches `cenc_encrypt_packet`, which passes a null VP9 config pointer to `gf_vp9_parse_sample`; UBSan reports the null member access in the immediate callee with `cenc_encrypt_packet` in the stack.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-007`
- 文件: `src/filters/encrypt_cenc_isma.c`
- 函数: `cenc_encrypt_packet`
- 类型: `Null Pointer Dereference`
- 说明: 无

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T031107Z.stdout.txt) | [stderr](runs/20260603T031107Z.stderr.txt) | [json](runs/20260603T031107Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T031141Z.stdout.txt) | [stderr](runs/20260603T031141Z.stderr.txt) | [json](runs/20260603T031141Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
