# case-019 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer, reported through the ASan runtime.
- Reason: A MagickCore harness reproducibly drives `WriteVIFFImage` into the colormapped `AcquireQuantumMemory()` failure path after `pixel_info` has been allocated. `ThrowWriterException` returns without `RelinquishVirtualMemory(pixel_info)`, and LSan reports the leaked allocation with a stack through `coders/viff.c:1101`.

## Target

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Worktree dirty at init: True (`build/`, `imagemagick.csv`, and `row-validation-output/` were untracked)
- Sanitizer binary input from orchestrator: /home/kery-qi/yf/imagemagick/build/utilities
- Utility wrapper SHA-256: 6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4
- Real utility executable SHA-256: ec940ba1157f2ca3914563be1e2070f4efd23f6072ff873e8c747cff0b3a59e8
- Related sanitized library: /home/kery-qi/yf/imagemagick/build/MagickCore/.libs/libMagickCore-7.Q16HDRI.so
- Related library SHA-256: 5298ad45a7870b7cc90863faaa8752d3745d859c0cd24138180b08cd2cb45d31
- Sanitizer family: ASan/UBSan build with LeakSanitizer enabled for the confirming harness runs.

## Validation Mode

- Mode: library-harness
- Mode reason: `coders/viff.c` is part of the `libMagickCore` image coder library. The provided `magick` executable reaches the encoder, but the CLI cannot practically create a `PseudoClass` image with an allocation failure exactly at the VIFF colormap allocation; ImageMagick also clamps the `system:max-memory-request` policy to at least 16 MiB. A harness is appropriate for this library error path.
- Confirming target: sanitized `libMagickCore-7.Q16HDRI.so` via the public `WriteImage()` dispatch path.
- Auxiliary executable run: `/home/kery-qi/yf/imagemagick/build/utilities/magick` was used to generate and inspect the small paletted input and to test the executable VIFF output path. Those CLI runs were not used as confirmation.

## Harness Details

- Harness used: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/pocs/viff_leak_harness.c
- Harness necessity: the defect is in a MagickCore library encoder error path, and the executable CLI could not reliably force the required post-`pixel_info` allocation failure without source changes.
- Run script: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/pocs/run_harness.sh
- Harness binary: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/build/viff_leak_harness
- Harness source SHA-256: c9501fee4a44b82b6b3c9fa2fec1549618926efb4ff1fab61f82479eb36b1a4b
- Harness binary SHA-256: 3b6f84ba552ee1b99eb589126d162aaf3be2a34aa701a2cf0f5be2e64ed27ba0
- Related library: /home/kery-qi/yf/imagemagick/build/MagickCore/.libs/libMagickCore-7.Q16HDRI.so (`libMagickCore`).
- Related library API/entrypoint: public `ReadImage()` loads a PNG palette image, then public `WriteImage()` dispatches to the internal VIFF encoder `WriteVIFFImage`.
- Related library entrypoint: public `ReadImage()` loads a PNG palette image, then public `WriteImage()` dispatches to the internal VIFF encoder `WriteVIFFImage`.
- Harness design rationale: the harness first reads a valid non-gray `PseudoClass` PNG normally, then installs `SetMagickMemoryMethods()` handlers that return `NULL` only for `3 * image->colors` bytes. For the current input this is 720 bytes, the exact `viff_colormap` allocation size at `coders/viff.c:1146`. This makes the allocation failure deterministic without modifying repository source.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019
- Workspace directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/workspace
- Build directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/build
- PoC directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/pocs
- Input directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/inputs
- Run directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/runs
- Artifact directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/imagemagick/build and repository source tree.

## Case

- ID: case-019
- File: coders/viff.c
- Function: WriteVIFFImage
- Type: Memory Leak
- Notes: CSV row 19 supplied no extra notes.

## PoC

- Input: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/inputs/paletted-256.png
- Input SHA-256: f72a704ba96b931a5fcb150d640e7226e78ab0c71be505928cb4cd7cffd18abe
- Command: `/home/kery-qi/yf/imagemagick/row-validation-output/case-019/pocs/run_harness.sh`
- Working directory: /home/kery-qi/yf/imagemagick/row-validation-output/case-019
- Environment set by run script: `LD_LIBRARY_PATH=/home/kery-qi/yf/imagemagick/build/MagickCore/.libs:/home/kery-qi/yf/imagemagick/build/MagickWand/.libs`, `ASAN_OPTIONS=detect_leaks=1:halt_on_error=0:allocator_may_return_null=1:symbolize=1`, `LSAN_OPTIONS=detect_leaks=1`, `UBSAN_OPTIONS=halt_on_error=0:print_stacktrace=1`
- Timeout: 20 seconds per validator run.
- Confirming run logs: /home/kery-qi/yf/imagemagick/row-validation-output/case-019/runs/20260603T173529Z.stderr.txt and /home/kery-qi/yf/imagemagick/row-validation-output/case-019/runs/20260603T173532Z.stderr.txt

## Evidence

- Run count: 2 confirming harness runs after fixing the harness output path; both reproduced the same leak. Earlier exploratory logs are present in `runs/` but are not used as confirmation.
- Exit code: 0 for both confirming validator runs. The validator classifier detected ASan/LSan in stderr.
- Sanitizer kind: LeakSanitizer.
- Relevant excerpt:

```text
faulting_acquire: returning NULL for 720 bytes
WriteImage status=0 fail_size=720 fail_count=1
viff_leak_harness: MemoryAllocationFailed ... @ error/viff.c/WriteVIFFImage/1149.
ERROR: LeakSanitizer: detected memory leaks
Direct leak of 4128 byte(s) in 1 object(s) allocated from:
  AcquireVirtualMemory ... MagickCore/memory.c:738
  WriteVIFFImage ... coders/viff.c:1101
  WriteImage ... MagickCore/constitute.c:1342
  main ... pocs/viff_leak_harness.c:88
Indirect leak of 256 byte(s) in 1 object(s) allocated from:
  AcquireVirtualMemory ... MagickCore/memory.c:747
  WriteVIFFImage ... coders/viff.c:1101
SUMMARY: AddressSanitizer: 4384 byte(s) leaked in 2 allocation(s).
```

- Relevant source frames:
  - `coders/viff.c:1101` allocates `pixel_info=AcquireVirtualMemory((size_t) packets,sizeof(*pixels));`.
  - `coders/viff.c:1146` allocates `viff_colormap=AcquireQuantumMemory(image->colors,3*sizeof(*viff_colormap));`.
  - `coders/viff.c:1149` calls `ThrowWriterException(ResourceLimitError,"MemoryAllocationFailed")` when `viff_colormap` allocation fails.
  - The only normal `pixel_info=RelinquishVirtualMemory(pixel_info);` is later at `coders/viff.c:1249`, so this error path skips it.

## Reasoning

The confirming harness uses the library's public read/write APIs and the sanitized MagickCore library. It sets up a valid non-gray `PseudoClass` image so `WriteVIFFImage` enters the colormapped branch. The custom memory handler fails only the exact colormap allocation size, and the error reported by ImageMagick is at `WriteVIFFImage/1149`. LSan then reports both the `MemoryInfo` object and its 256-byte pixel buffer as leaked, with allocation stacks through `WriteVIFFImage` line 1101. This directly validates the reported memory leak in `coders/viff.c::WriteVIFFImage`.

## Limitations

The leak requires an allocation failure on the colormap buffer after the VIFF pixel buffer is allocated. The ordinary `magick` CLI path was exercised but did not provide a practical way to force that exact failure; the source policy floor for `system:max-memory-request` is 16 MiB, and CLI quantization kept small palette images below that threshold. The harness therefore uses deterministic allocator fault injection through MagickCore's public memory-method hook.

## Remediation Hint

Before the `ThrowWriterException` at `coders/viff.c:1149`, release `pixel_info` with `RelinquishVirtualMemory(pixel_info)`. A single cleanup label for the VIFF writer's post-`pixel_info` error paths would reduce the chance of future missed releases.
