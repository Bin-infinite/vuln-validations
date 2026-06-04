# GPAC latest 复测汇总

复测日期：2026-06-04
latest upstream HEAD：db3815307d1594fc34cb757d4509834a9d2e12bf
old baseline：1d334557b18021a3aef3d17e1e72a0808d3e4e46
sanitizer build：/tmp/gpac-latest-wt/bin/gcc
复测目录：/tmp/gpac-latest-recheck-20260604

结论：原先 verify confirmed 的 28 个漏洞中，latest 上 27 个仍可用 ASan/UBSan/LSan 证据复现；1 个不再复现。

仍存在：
case-001, case-004, case-007, case-014, case-015, case-017, case-023, case-024, case-025, case-026, case-028, case-029, case-037, case-042, case-043, case-044, case-045, case-046, case-049, case-052, case-054, case-056, case-059, case-061, case-063, case-065, case-069

不再复现：
case-076

case-076 说明：
旧 PoC 在 latest 上运行返回 0，没有 sanitizer 报告，日志为：
/tmp/gpac-latest-recheck-20260604/cases/case-076/runs/manual2.stderr.txt
/tmp/gpac-latest-recheck-20260604/cases/case-076/runs/latest.stderr.txt

又额外构造了 chunk_size 恰好为 28 的边界样本，运行同样返回 0 且没有 ASan/UBSan：
/tmp/gpac-latest-recheck-20260604/cases/case-076/inputs/opendml_wrap_boundary28.avi
/tmp/gpac-latest-recheck-20260604/cases/case-076/runs/boundary28.stderr.txt

代码差异显示 latest 将 src/media_tools/avilib.c 中的检查从 chunk_size < 24 改为 chunk_size < 28，旧样本触发点被该检查拦截。

注意：/tmp/gpac-latest-recheck-20260604/cases/case-076/result.json 仍是 old baseline 的历史 confirmed 结果，repo_commit 字段也是旧 commit；latest 计数以本汇总和 latest 运行日志为准。
