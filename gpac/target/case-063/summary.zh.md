# Sanitizer 漏洞验证报告

- 输出目录: `/home/kery-qi/yf/gpac/row-validation-output/case-063`
- 英文详细报告: [reports/case.md](reports/case.md)

## 验证结论

- 结论: **成功验证**
- 状态: `confirmed`
- 验证模式: `executable-poc`
- 是否使用 harness: 否
- 运行次数: 5 次已捕获运行，其中最后 2 次 H.263 PoC 为确认性运行；前 3 次 raw-video 探索运行因无关 `filter_props.c` UBSan 提前中止，未作为确认依据。
- 简要原因: 使用 sanitizer 构建的 `gpac` 可执行文件运行本地过滤器图时，`restamp:fps=-1/0` 使 `restamp_configure_pid` 在 `src/filters/restamp.c:206` 对零分母执行除法，UBSan 两次稳定报告 divide-by-zero。

## 目标信息

- 仓库: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Sanitizer 构建目录: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- 确认可执行文件: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac`
- 可执行文件 SHA-256: `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- Sanitizer 类型: UBSan

## Case 信息

- ID: `case-063`
- 文件: `src/filters/restamp.c`
- 函数: `restamp_configure_pid`
- 漏洞类型: `Divide By Zero`

## PoC 与证据

- PoC 脚本: `/home/kery-qi/yf/gpac/row-validation-output/case-063/pocs/run_restamp_divzero.sh`
- 输入文件: `/home/kery-qi/yf/gpac/row-validation-output/case-063/inputs/minimal.h263`
- 执行命令: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/gpac -i minimal.h263 rfh263:fps=30/1 restamp:fps=-1/0 inspect:log=null`
- 确认日志 1: `runs/20260603T105338Z.stderr.txt`
- 确认日志 2: `runs/20260603T105446Z.stderr.txt`
- Sanitizer 证据: `/home/kery-qi/yf/gpac/src/filters/restamp.c:206:10: runtime error: division by zero`
- 关键调用栈: `restamp_configure_pid` -> `gf_filter_pid_configure` -> `gf_filter_pid_connect_task` -> `gpac_main`

## 状态说明

- 本 case 为成功验证。
- “未成功验证”不适用于本 case；该词仅用于说明完成门槛的其它可能状态。
- 机器可读结果将在最终检查后写入 [result.json](result.json)。
