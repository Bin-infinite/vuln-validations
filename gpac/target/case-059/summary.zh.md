# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 10:42:25 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-059`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: member access within null pointer of type 'GF_XMLNode' (aka 'struct _xml_node')
- 运行次数: 2
- 原因: the minimal harness calls the exported parser entrypoint with `bsroot == NULL` and a valid output bitstream; both captured runs stop at `src/utils/xml_bin_custom.c:556:53`.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-059/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-059`
- 文件: `src/utils/xml_bin_custom.c`
- 函数: `gf_xml_parse_bit_sequence_bs`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: the case targets an exported library parser function rather than a single required CLI-only input surface, so a minimal library harness is appropriate to validate the public API behavior directly.
- 关联 lib/library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- 关联 API/入口点: `GF_Err gf_xml_parse_bit_sequence_bs(GF_XMLNode *bsroot, const char *parent_url, const char *base_media, GF_BitStream *bs)`
- 为什么这样写 harness: the harness allocates a valid dynamic write `GF_BitStream` with `gf_bs_new`, passes `NULL` only for `bsroot`, and calls the target entrypoint once. This isolates the suspected null-root dereference from unrelated parser setup.
- Harness 证据角色: confirming evidence for the library-harness validation mode.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T104010Z.stdout.txt) | [stderr](runs/20260603T104010Z.stderr.txt) | [json](runs/20260603T104010Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T104028Z.stdout.txt) | [stderr](runs/20260603T104028Z.stderr.txt) | [json](runs/20260603T104028Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
