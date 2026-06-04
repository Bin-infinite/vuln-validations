# case-018 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reports leaked allocations from resized images created by `AutoResizeImage()` and retained by `WriteICONImage()` after the `AcquireIconDirectory()` failure path.
- Reason: `WriteICONImage()` stores the auto-resized image list in `images` at `coders/icon.c:1050`, but if `AcquireIconDirectory(number_scenes)` fails at `coders/icon.c:1090-1092`, it calls the generic `ThrowWriterException` path, which closes the blob and returns without `DestroyImageList(images)`.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True
- Binary provided by orchestrator: /home/kery-qi/yf/imagemagick/build/utilities
- Confirming executable: /home/kery-qi/yf/imagemagick/build/utilities/magick
- ELF executed by libtool wrapper: /home/kery-qi/yf/imagemagick/build/utilities/.libs/magick
- Binary SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- Sanitizer family: ASan/LSan and UBSan build, configured with `-fsanitize=address,undefined`; leak detection enabled with `detect_leaks=1`.

## Validation Mode

- Mode: executable-poc
- Mode reason: `WriteICONImage` is the registered ICON/ICO encoder and is reached by writing an `.ico` file through the sanitized `magick` executable.
- Confirming target: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Auxiliary harness used: no. A preload fault-injection library was used only to make the executable's allocation-failure path deterministic; no custom harness called ImageMagick APIs directly.

## Harness Details

- Harness used: no
- Harness necessity: not applicable
- Related library: not applicable
- Related library API/entrypoint: not applicable
- Harness design rationale: not applicable
- Harness evidence role: not applicable

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-018
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-018/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-018/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-018/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-018/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-018/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-018/artifacts
- Shared read-only artifacts: repository checkout and sanitizer build under /home/kery-qi/yf/imagemagick

## Case

- ID: case-018
- File: coders/icon.c
- Function: WriteICONImage
- Type: Memory Leak
- Notes: CSV row JSON was `{"file":"coders/icon.c","function":"WriteICONImage","id":"case-018","type":"Memory Leak"}`.

## PoC

- Files:
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-018/pocs/fail_acquire_magick_memory.c
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-018/build/fail_acquire_magick_memory.so
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-018/pocs/run_icon_autoresize_alloc_failure.sh
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-018/inputs/icon-autoresize-fail.ico
- Fault-injection calibration: logging showed `FAIL_ACQUIRE_MAGICK_MEMORY_CALL=1775` maps to an `AcquireMagickMemory(16)` call at `coders/icon.c:141`, reached from `WriteICONImage` at `coders/icon.c:1091`.
- Exact confirming command:

```bash
python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --out /home/kery-qi/yf/imagemagick/row-validation-output/case-018 \
  --cwd /home/kery-qi/yf/imagemagick \
  --timeout 20 \
  --enable-leaks \
  -- bash -lc 'FAIL_ACQUIRE_MAGICK_MEMORY_CALL=1775 /home/kery-qi/yf/imagemagick/row-validation-output/case-018/pocs/run_icon_autoresize_alloc_failure.sh'
```

- Command executed by run script:

```bash
/home/kery-qi/yf/imagemagick/build/utilities/magick \
  -size 256x256 xc:red \
  -define icon:auto-resize=16,32 \
  /home/kery-qi/yf/imagemagick/row-validation-output/case-018/inputs/icon-autoresize-fail.ico
```

- Working directory: /home/kery-qi/yf/imagemagick
- Environment: `LD_PRELOAD=/home/kery-qi/yf/imagemagick/row-validation-output/case-018/build/fail_acquire_magick_memory.so`, `FAIL_ACQUIRE_MAGICK_MEMORY_CALL=1775`, `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1`, `LSAN_OPTIONS=detect_leaks=1`, `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`.
- Timeout: 20 seconds

## Evidence

- Run logs:
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-018/runs/20260603T172940Z.run.json, exit 134, LSan detected.
  - /home/kery-qi/yf/imagemagick/row-validation-output/case-018/runs/20260603T172947Z.run.json, exit 134, LSan detected.
- Run count: 2 confirming executable runs
- Sanitizer kind: LSan via ASan leak detection. The classifier also sees unrelated pre-existing UBSan function-pointer diagnostics during CLI setup.
- Relevant excerpt:

```text
fail_acquire_magick_memory: failing AcquireMagickMemory call 1775 size 16
  bt[2] ... libMagickCore-7.Q16HDRI.so.10(+0x124f756)
  bt[3] ... libMagickCore-7.Q16HDRI.so.10(+0x1246cfa)
magick: MemoryAllocationFailed `.../inputs/icon-autoresize-fail.ico' @ error/icon.c/WriteICONImage/1092.

ERROR: LeakSanitizer: detected memory leaks
Indirect leak of 27024 byte(s) in 2 object(s) allocated from:
    #3 CloneImage .../MagickCore/image.c:817:25
    #4 ResizeImage .../MagickCore/resize.c:3828:16
    #5 AutoResizeImage .../coders/icon.c:976:13
    #6 WriteICONImage .../coders/icon.c:1050:14
SUMMARY: AddressSanitizer: 100270 byte(s) leaked in 56 allocation(s).
```

- Relevant stack/source frames:
  - `coders/icon.c:976`: `AutoResizeImage()` calls `ResizeImage()`.
  - `coders/icon.c:1050`: `WriteICONImage()` stores the returned list in `images`.
  - `coders/icon.c:1090-1092`: `AcquireIconDirectory(number_scenes)` fails and `ThrowWriterException` returns without freeing `images`.
  - `coders/icon.c:990-994`: the ICON-specific cleanup macro would destroy `images`, but this error path does not use it.

## Reasoning

The CLI command drives the real sanitizer-built `magick` executable through the ICON writer by writing an `.ico` output and setting `icon:auto-resize=16,32`. This forces `AutoResizeImage()` to create two resized `Image` objects before the ICON directory is allocated. The preload library then returns `NULL` only for the calibrated allocation at `AcquireIconDirectory()`, which produces the `MemoryAllocationFailed` error at `WriteICONImage/1092`.

The source error path uses `ThrowWriterException(ResourceLimitError,"MemoryAllocationFailed")`. That macro closes the output blob and returns, but it does not destroy the temporary `images` list. LSan consistently reports leaked allocations whose stack includes `ResizeImage`, `AutoResizeImage`, and `WriteICONImage`, so the reported memory leak in `coders/icon.c::WriteICONImage` is confirmed.

## Limitations

- The PoC uses local LD_PRELOAD fault injection to make a low-probability allocation failure deterministic. This validates the cleanup bug in the executable path, but normal systems may only hit it under memory pressure or allocator failure.
- The sanitizer build emits unrelated UBSan function-pointer diagnostics from `MagickCore/splay-tree.c` during startup. They do not affect the LSan finding because UBSan is configured to continue in the run script and the leak stack is tied to `coders/icon.c`.
- The provided binary path was a directory; the report records the actual wrapper and ELF executable used for confirmation.

## Remediation Hint

At `coders/icon.c:1091-1092`, use the ICON cleanup path before returning on `AcquireIconDirectory()` failure, for example by replacing the generic `ThrowWriterException` with cleanup that destroys `images` and closes the blob, matching the `ThrowICONWriterException` behavior.
