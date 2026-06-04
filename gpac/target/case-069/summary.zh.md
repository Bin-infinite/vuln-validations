# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 11:21:39 UTC
- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-069`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: 确认证据为 ASan `heap-buffer-overflow`，触发点在 `src/filters/rewrite_mhas.c:199` 的 `mhasmx_process`，分配栈显示同一函数第 167 行只分配了 3 字节。较早的 UBSan 日志来自 GPAC CLI 启动/参数路径的既有问题，不作为本 case 的确认依据。
- 运行次数: 6
- 原因: MPHA 重写路径中 `size = pck_size + hdr_size` 使用 32 位加法；当 `pck_size` 接近 `UINT32_MAX` 且 `hdr_size` 为 5 时，结果回绕为 3，随后复制 `0xFFFFFFFE` 字节导致越界写。

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 二进制 SHA-256: `None`
- `gpac` SHA-256: `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- `libgpac.so.16.16.0` SHA-256: `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- `rewrite_mhas.o` SHA-256: `f93022b7db261dfdf4100f73415c3a3bfce11c7ad404caecb1821f5c4076fa26`
- 记录来源: `/home/kery-qi/yf/gpac/row-validation-output/case-069/row.json`
- 记录来源类型: `record_file`

## Case 信息

- ID: `case-069`
- 文件: `src/filters/rewrite_mhas.c`
- 函数: `mhasmx_process`
- 类型: `Integer Overflow`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: `/home/kery-qi/yf/gpac/row-validation-output/case-069/pocs/mhasmx_overflow_harness.c`
- 为什么必须使用 harness: 通过普通文件输入构造接近 `UINT32_MAX` 的 MPHA 包需要多 GB 数据，并且 GPAC CLI 启动路径会先触发与本 case 无关的既有 UBSan 诊断。该 harness 隔离 filter packet 合约，同时保留 sanitizer 构建产物中的目标对象文件。
- 关联 lib/library: GPAC `libgpac` filter library，具体对象为 `build/sanitizer/src/filters/rewrite_mhas.o`。
- 关联 API/入口点: `ufmhas` filter 注册的内部处理回调 `mhasmx_process(GF_Filter *)`。
- 为什么这样写 harness: harness 构造 MPHA 模式下的最小 `GF_MHASMxCtx`，只 stub 该回调需要的包/过滤器管线函数，映射一个可读的 `0xFFFFFFFE` 字节源区间，并让 `gf_filter_pck_get_data` 返回该长度，从而驱动原始代码计算 `hdr_size = 5`、`size` 回绕为 `3`、只分配 3 字节输出包后执行大长度复制。
- Harness 证据角色: 确认证据。

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | 1 | UBSan | [stdout](runs/20260603T111307Z.stdout.txt) | [stderr](runs/20260603T111307Z.stderr.txt) | [json](runs/20260603T111307Z.run.json) |
| 2 | 1 | UBSan | [stdout](runs/20260603T111349Z.stdout.txt) | [stderr](runs/20260603T111349Z.stderr.txt) | [json](runs/20260603T111349Z.run.json) |
| 3 | 1 | UBSan | [stdout](runs/20260603T111423Z.stdout.txt) | [stderr](runs/20260603T111423Z.stderr.txt) | [json](runs/20260603T111423Z.run.json) |
| 4 | -6 | ASan | [stdout](runs/20260603T111700Z.stdout.txt) | [stderr](runs/20260603T111700Z.stderr.txt) | [json](runs/20260603T111700Z.run.json) |
| 5 | -6 | ASan | [stdout](runs/20260603T111823Z.stdout.txt) | [stderr](runs/20260603T111823Z.stderr.txt) | [json](runs/20260603T111823Z.run.json) |
| 6 | -6 | ASan | [stdout](runs/20260603T111902Z.stdout.txt) | [stderr](runs/20260603T111902Z.stderr.txt) | [json](runs/20260603T111902Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
