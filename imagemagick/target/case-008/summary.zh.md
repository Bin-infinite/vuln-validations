# Sanitizer 漏洞验证报告

- 生成时间: 2026-06-03 12:11:19 UTC
- 输出目录: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008`

## 验证结论

- 结论: **成功验证**
- 状态: `confirmed`
- 验证模式: `executable-poc`
- 运行次数: 3 次捕获运行，其中 2 次为目标确认运行。
- Sanitizer 证据: UBSan 在 `../coders/xcf.c:756:15` 报告 `9.22337e+18 is outside the range of representable values of type 'long long'`，栈顶为 `load_level -> load_hierarchy -> ReadOneLayer -> ReadXCFImage`。
- 简要原因: PoC 使用 XCF v004 的 64-bit tile offset，把首个 tile offset 设置到接近 `INT64_MAX`，并把下一个 tile offset 设置为 0，触发 `load_level` 中 `offset + TILE_WIDTH * TILE_WIDTH * 4 * 1.5` 的结果转回 `MagickOffsetType` 时越界。

## 目标信息

- 仓库: `/home/kery-qi/yf/imagemagick`
- Commit: `3fcd081c0278427fc0e8ac40ef75c0a1537792f7`
- 初始化时工作区有未提交变更: `true`
- 用户提供的 sanitizer binary 路径: `/home/kery-qi/yf/imagemagick/build/utilities`
- 实际确认执行文件: `/home/kery-qi/yf/imagemagick/build/utilities/magick`
- 实际执行文件 SHA-256: `ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8`
- Sanitizer: ASan/UBSan 构建，本 case 使用 UBSan 证据确认。

## Case 信息

- ID: `case-008`
- 文件: `coders/xcf.c`
- 函数: `load_level`
- 类型: `Integer Overflow`
- 记录来源: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/row.json`

## PoC 与运行

- 输入文件: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/inputs/xcf-load-level-offset-overflow.xcf`
- 输入 SHA-256: `a3bca5cbbc1c6aebe6f46569ac25e0a4a983a66a2f70b80ce8e0646b222f31a3`
- 生成脚本: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/pocs/generate_xcf_overflow.py`
- 确认命令: `bash -lc 'UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1 ./build/utilities/magick identify /home/kery-qi/yf/imagemagick/row-validation-output/case-008/inputs/xcf-load-level-offset-overflow.xcf'`
- 工作目录: `/home/kery-qi/yf/imagemagick`
- 关键日志: `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/runs/20260603T120835Z.stderr.txt` 和 `/home/kery-qi/yf/imagemagick/row-validation-output/case-008/runs/20260603T120854Z.stderr.txt`

## 说明

验证必须使用 executable-poc，因为目标代码通过 ImageMagick 命令行工具的正常 XCF 文件解析路径进入；本次没有使用自写 harness。运行中还出现了 `MagickCore/splay-tree.c` 的启动阶段 UBSan function pointer type mismatch 报告，它与本 CSV row 无关；确认依据是后续直接命中 `coders/xcf.c:756` 的 UBSan 报告。

## 报告链接

- 英文详细报告: [reports/case.md](reports/case.md)
- 机器可读结果: [result.json](result.json)

## 状态说明

- `成功验证` 表示 PoC 触发了 sanitizer 诊断，并且证据能关联到目标文件、目标函数或直接调用链。
- `未成功验证` 表示没有得到可确认该 case 的 sanitizer 证据。
