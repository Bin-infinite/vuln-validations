# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 17:01:20 UTC
- 输出目录: `/home/kery-qi/yf/radare2/row-validation-output/case-002`

## 验证结论

- 结论: **成功验证**
- 状态: `成功验证`
- 验证模式: `library-harness`
- Sanitizer 证据: UBSan: applying non-zero offset 1 to null pointer
- 运行次数: 2
- 原因: 将空基址指针和非零偏移传入目标 helper 后，执行到 `r_read_at_le64` 内部的指针运算，UBSan 稳定报告 `applying non-zero offset 1 to null pointer`。

## 目标信息

- 仓库: `/home/kery-qi/yf/radare2`
- Commit: `a2bb4f058c410f9ef988f9ce13b37303b9d739e8`
- 初始化时工作区有未提交变更: `True`
- Sanitizer 二进制: `/home/kery-qi/yf/radare2/build`
- 二进制 SHA-256: 提供的目标是 build 目录，目录本身无 SHA-256；代表性可执行文件 `/home/kery-qi/yf/radare2/build/binr/radare2/radare2` 的 SHA-256 为 `ce482e32c0a23332736d0ade364e396bc5604d2f2967ac3ea5d811205bd6c7d8`。
- 记录来源: ``
- 记录来源类型: `record_json`

## Case 信息

- ID: `case-002`
- 文件: `libr/include/r_endian.h`
- 函数: `r_read_at_le64`
- 类型: `Null Pointer Dereference`
- 说明: 无

## Harness 说明

- 是否使用自编 harness: yes, `/home/kery-qi/yf/radare2/row-validation-output/case-002/pocs/r_read_at_le64_null_harness.c`
- 为什么必须使用 harness: 目标函数是公开头文件中的 `static inline` helper，需要一个很小的调用者在 UBSan 下实例化并插桩这段内联代码。
- 关联 lib/library: radare2 的公开 include/library API，具体为 libr 组件使用的 `libr/include/r_endian.h`。
- 关联 API/入口点: `r_read_at_le64(const void *src, size_t offset)`
- 为什么这样写 harness: harness 通过 noinline 包装函数调用 `r_read_at_le64(NULL, 1)`。偏移值 `1` 保持输入最小，同时强制表达式 `((const ut8*)src) + offset` 在空基址上执行。
- Harness 证据角色: 该 harness 是本次 `library-harness` 验证模式下的确认性证据。

## 运行与证据

| 序号 | Exit code | Sanitizer | stdout | stderr | run JSON |
| ---: | ---: | --- | --- | --- | --- |
| 1 | -6 | UBSan | [stdout](runs/20260603T165901Z.stdout.txt) | [stderr](runs/20260603T165901Z.stderr.txt) | [json](runs/20260603T165901Z.run.json) |
| 2 | -6 | UBSan | [stdout](runs/20260603T165917Z.stdout.txt) | [stderr](runs/20260603T165917Z.stderr.txt) | [json](runs/20260603T165917Z.run.json) |

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
- `证据不明确` 表示 sanitizer 触发点与该 case 的关系不足以确认。
- `已跳过` 表示该 case 不适合当前 sanitizer 验证或缺少必要 instrumentation。
- `阻塞` 表示环境、构建、输入格式或依赖问题阻止了验证。
