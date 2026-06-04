# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 09:52:04 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-029`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: member access within null pointer of type 'GF_FilterPid' (aka 'struct __gf_filter_pid')；LSan: detected memory leaks
- 运行次数: 3
- 原因: `naludmx_set_hevc_oinf` allocates a `GF_OperatingPointsInformation` entry at `src/filters/reframe_nalu.c:931`; when the later `LHEVC_ProfileTierLevel` allocation at line 943 fails, line 944 returns `GF_OUT_OF_MEM` without calling `gf_isom_oinf_del_entry(oinf)`.

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-029/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-029`
- 文件: `src/filters/reframe_nalu.c`
- 函数: `naludmx_set_hevc_oinf`
- 类型: `Memory Leak`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes
- 为什么必须使用 harness: The leak is on an out-of-memory branch after OINF allocation. There is no practical CLI input that deterministically makes only the `LHEVC_ProfileTierLevel` allocation fail while preserving prior allocations, so a local harness injects that allocator failure.
- 关联 lib/library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- 关联 API/入口点: Local function `naludmx_set_hevc_oinf` in `src/filters/reframe_nalu.c`, reached by computing `libgpac` base plus symbol offset `0x1c70b28`.
- 为什么这样写 harness: The harness builds a minimal `GF_NALUDmxCtx` with one HEVC VPS entry whose extension is present, sets `max_layers = 2` and `num_profile_tier_level = 1`, then interposes `gf_malloc` only for the compiled allocation call returning from offset `0x1c710f1`. This forces line 943 to fail after line 931 has allocated the OINF container and its lists.
- Harness 证据角色: Confirming evidence. It executes the sanitizer-built `libgpac` code, not a recompiled copy of the target function.

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | UBSan | [stdout](runs/20260603T094724Z.stdout.txt) | [stderr](runs/20260603T094724Z.stderr.txt) | [json](runs/20260603T094724Z.run.json) |
| 2 | 23 | ASan, LSan | [stdout](runs/20260603T094924Z.stdout.txt) | [stderr](runs/20260603T094924Z.stderr.txt) | [json](runs/20260603T094924Z.run.json) |
| 3 | 23 | ASan, LSan | [stdout](runs/20260603T094943Z.stdout.txt) | [stderr](runs/20260603T094943Z.stderr.txt) | [json](runs/20260603T094943Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
