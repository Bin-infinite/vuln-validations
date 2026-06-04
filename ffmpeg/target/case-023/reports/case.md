# case-023 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reported a direct leak on two leak-enabled runs.
- Reason: The leak stack allocates a dynamic AVIO buffer in `write_parameter_block()` and returns through the recon-gain invalid-parameter error path before `ffio_free_dyn_buf()` is reached.

## Target

- Repository: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- Worktree dirty at init: true
- Binary/build path: `/home/kery-qi/yf/ffmpeg/build`
- Representative executable SHA-256: `ceaffc565e394b09dc5e34c19bfe859c3960692feec0bb5ab4eb527a3f25a8d6` for `/home/kery-qi/yf/ffmpeg/build/ffmpeg`
- Harness SHA-256: `631874957a594bfc86978dfa97b155e2aa950fc30e98f97cf6da0a49507d222d`
- Sanitizer family: ASan/UBSan build with LeakSanitizer enabled for the confirming runs. `ffmpeg -version` shows `-fsanitize=address,undefined`; `validate_case.py run --enable-leaks` set `detect_leaks=1`.

## Validation Mode

- Mode: library-harness
- Mode reason: `libavformat/iamf_writer.c` is library code in `libavformat.a`; the reachable public helper for this path is `ff_iamf_write_parameter_blocks()`. The `ffmpeg` executable can create normal IAMF stream-group metadata, but the CLI does not expose a way to attach arbitrary `AV_PKT_DATA_IAMF_RECON_GAIN_INFO_PARAM` packet side data with a deliberately malformed internal IAMF parameter definition.
- Confirming target: sanitizer-linked harness calling the libavformat helper from the sanitizer build.
- Auxiliary harness used: no. The harness is the confirming target for this library-code case.

## Harness Details

- Harness used: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness.c`
- Run script: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/pocs/run_iamf_recon_gain_leak.sh`
- Harness necessity: The suspected leak depends on a recon-gain packet side-data object and an IAMF parameter definition whose `audio_element->celement` is null after `avio_open_dyn_buf()` succeeds. That internal state is not constructible from the `ffmpeg` CLI stream-group options.
- Related library: `/home/kery-qi/yf/ffmpeg/build/libavformat/libavformat.a`
- Related library API/entrypoint: `ff_iamf_write_parameter_blocks(const IAMFContext *, AVIOContext *, const AVPacket *, void *)`, which immediately calls the suspected static function `write_parameter_block()`.
- Harness design rationale: The harness allocates one recon-gain `AVIAMFParamDefinition` for the IAMF context and one for packet side data, gives them the same `parameter_id`, sets `element->celement = NULL`, opens an output dynamic AVIO buffer, and calls `ff_iamf_write_parameter_blocks()`. All harness-owned allocations and the output AVIO buffer are freed in cleanup so LSan reports the leaked inner dynamic buffer from the target function only.
- Harness evidence role: confirming evidence.

## Workspace

- Output directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023`
- Workspace directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/workspace`
- Build directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/build`
- PoC directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/pocs`
- Input directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/inputs` (no external input file required)
- Run directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/runs`
- Artifact directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/artifacts`
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/ffmpeg` and sanitizer build `/home/kery-qi/yf/ffmpeg/build`

## Case

- ID: `case-023`
- File: `libavformat/iamf_writer.c`
- Function: `write_parameter_block`
- Type: Memory Leak
- CSV row: `{"file":"libavformat/iamf_writer.c","function":"write_parameter_block","id":"case-023","type":"Memory Leak"}`

## PoC

- Source file: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness.c`
- Source SHA-256: `8998bff6ecf6a10e4bb64288f71a6116ba1702707b967b3fc557a30e17d60bd6`
- Reproducer script SHA-256: `631d8dfe06f8cba0d0654db7b78fb7cb23981d6ceedd8937e55840d644b6916b`
- Compile command:

```sh
clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -I. -Ibuild -pthread \
  -o row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness \
  row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness.c \
  build/libavformat/libavformat.a build/libavcodec/libavcodec.a build/libavutil/libavutil.a \
  -Wl,--start-group build/libavformat/libavformat.a build/libavcodec/libavcodec.a build/libavutil/libavutil.a -Wl,--end-group \
  -lm -latomic -lbz2 -lz -llzma -ldrm -lX11 -pthread
```

- Confirming command:

```sh
python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --out /home/kery-qi/yf/ffmpeg/row-validation-output/case-023 \
  --cwd /home/kery-qi/yf/ffmpeg \
  --timeout 10 \
  --enable-leaks \
  -- /home/kery-qi/yf/ffmpeg/row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness
```

- Working directory: `/home/kery-qi/yf/ffmpeg`
- Environment: captured in each run JSON. Confirming runs used `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=1:allocator_may_return_null=1` and `LSAN_OPTIONS=detect_leaks=1`.
- Timeout: 10 seconds

## Evidence

- Run count: 3 total validator runs; 2 leak-enabled confirming runs reproduced the leak. The first run intentionally used helper defaults with leak detection disabled and produced no finding.
- Confirming run logs:
  - `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/runs/20260603T113723Z.stderr.txt`
  - `/home/kery-qi/yf/ffmpeg/row-validation-output/case-023/runs/20260603T113756Z.stderr.txt`
- Confirming exit code: `-6` for both leak-enabled runs, caused by ASan aborting after LSan reported the leak.
- Sanitizer kind: LeakSanitizer under ASan.
- Relevant excerpt:

```text
ERROR: LeakSanitizer: detected memory leaks
Direct leak of 1336 byte(s) in 1 object(s) allocated from:
    #3 url_open_dyn_buf_internal /home/kery-qi/yf/ffmpeg/build/src/libavformat/aviobuf.c:1348:11
    #4 write_parameter_block /home/kery-qi/yf/ffmpeg/build/src/libavformat/iamf_writer.c:944:11
    #5 ff_iamf_write_parameter_blocks /home/kery-qi/yf/ffmpeg/build/src/libavformat/iamf_writer.c:1067:19
    #6 main /home/kery-qi/yf/ffmpeg/row-validation-output/case-023/pocs/iamf_recon_gain_leak_harness.c:63:11
SUMMARY: AddressSanitizer: 1336 byte(s) leaked in 1 allocation(s).
```

- Relevant source frames:
  - `libavformat/iamf_writer.c:944`: `avio_open_dyn_buf(&dyn_bc)` allocates the inner dynamic buffer.
  - `libavformat/iamf_writer.c:999-1001`: recon-gain invalid-parameter branch returns `AVERROR(EINVAL)` without closing `dyn_bc`.
  - `libavformat/iamf_writer.c:1037`: normal path would call `ffio_free_dyn_buf(&dyn_bc)`, but this is bypassed.

## Reasoning

The sanitizer evidence validates the CSV hypothesis. The harness reaches `ff_iamf_write_parameter_blocks()` with recon-gain packet side data, and the stack shows the static suspected function `write_parameter_block()` allocating the dynamic buffer at `iamf_writer.c:944`. The crafted invalid parameter definition then takes the checked error return at `iamf_writer.c:999-1001`. Because that return occurs before the normal `ffio_free_dyn_buf(&dyn_bc)` cleanup, LeakSanitizer consistently reports the direct 1336-byte allocation from `url_open_dyn_buf_internal()` as leaked. The two leak-enabled runs produced the same stack and leak size.

## Limitations

- This is a library-harness confirmation. I did not confirm the invalid internal IAMF state through the `ffmpeg` CLI because the executable options expose stream-group metadata but not arbitrary recon-gain packet side-data injection with a malformed internal context.
- The validation targets this specific recon-gain error branch. Other `write_parameter_block()` paths were not exhaustively tested.
- The initialized manifest records the provided binary as the build directory, so `manifest.json` has no directory SHA-256. The report includes the representative sanitizer executable SHA-256 and the harness SHA-256.

## Remediation Hint

Ensure every post-`avio_open_dyn_buf()` error path releases the dynamic buffer before returning. For this branch, route errors through a cleanup label or call `ffio_free_dyn_buf(&dyn_bc)` before returning `AVERROR(EINVAL)`.
