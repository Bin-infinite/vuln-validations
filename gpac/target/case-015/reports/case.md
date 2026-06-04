# case-015 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan stack-buffer-overflow in `stbl_RemoveChunk` at `src/isomedia/stbl_write.c:1332`
- Reason: A minimal sanitizer-linked library harness reaches the suspected function and reproducibly drives `stsc->nb_entries - sampleNumber` below zero as unsigned `u32` arithmetic, producing a huge `memmove` length and an ASan report in the target source line.

## Target

- Repository: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Worktree dirty at init: `True`
- Binary: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- Binary SHA-256: `None` because the provided path is a sanitizer build directory
- Concrete sanitizer artifact: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a`
- Concrete artifact SHA-256: `f3fe80afdef10e730f83b73aa31f1873a10d352abc0aff3bd0b6e51f7c5b0361`
- Sanitizer family: ASan and UBSan build flags are present; confirming evidence is ASan
- Build flags observed: `-fsanitize=address,undefined -fno-sanitize-recover -g -fno-omit-frame-pointer`

## Validation Mode

- Mode: library-harness
- Mode reason: `src/isomedia/stbl_write.c` is compiled into GPAC's `libgpac` library. The row target function is an internal sample-table routine, not a standalone executable input handler, so the case was validated by linking a local harness against the sanitizer-built GPAC library archive and calling the smallest relevant internal entrypoint.
- Confirming target: `/home/kery-qi/yf/gpac/row-validation-output/case-015/build/stbl_remove_chunk_underflow_harness`
- Auxiliary harness used: The harness is the confirming library PoC. No `MP4Box` or `gpac` executable-run result is used as confirmation.

## Workspace

- Output directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015`
- Workspace directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015/workspace`
- Build directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015/build`
- PoC directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015/pocs`
- Input directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015/inputs`
- Run directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015/runs`
- Artifact directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015/artifacts`
- Shared read-only artifacts: repository source under `/home/kery-qi/yf/gpac`, sanitizer build directory `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`, and sanitizer static archive `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a`

## Case

- ID: `case-015`
- File: `src/isomedia/stbl_write.c`
- Function: `stbl_RemoveChunk`
- Type: `Integer Overflow`
- Notes: CSV row 15 supplied only the file, function, id, and vulnerability type.

## PoC

- Files: `/home/kery-qi/yf/gpac/row-validation-output/case-015/pocs/stbl_remove_chunk_underflow_harness.c`, `/home/kery-qi/yf/gpac/row-validation-output/case-015/pocs/run_stbl_remove_chunk_underflow.sh`
- Harness SHA-256: `457b4fa58c76c0ca93ee57ec7d5dd1d6a4caf3ae2fba493c12ae7f3743203cdc`
- Run script SHA-256: `7f6112e41ac1451bb82dd93018f14a892b0765fc0f931fcc337a988b14764040`
- Built harness SHA-256: `1f33b64c3c2133225a097475cb5e4ede4ed8eacbebedd3604ceb3becbe096cce`
- Build command:

```sh
clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover \
  -I/home/kery-qi/yf/gpac/include -I/home/kery-qi/yf/gpac/build/sanitizer -DGPAC_HAVE_CONFIG_H \
  /home/kery-qi/yf/gpac/row-validation-output/case-015/pocs/stbl_remove_chunk_underflow_harness.c \
  /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac_static.a \
  -o /home/kery-qi/yf/gpac/row-validation-output/case-015/build/stbl_remove_chunk_underflow_harness \
  -lm -lGL -lGLU -lX11 -lz -lssl -lcrypto -ljpeg -lpng16 -lpthread -llzma -ldl
```

- Run command: `/home/kery-qi/yf/gpac/row-validation-output/case-015/pocs/run_stbl_remove_chunk_underflow.sh`
- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-015`
- Environment: sanitizer defaults captured in each run JSON, including `ASAN_OPTIONS=abort_on_error=1:symbolize=1:detect_leaks=0:allocator_may_return_null=1` and `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Timeout: 10 seconds

## Evidence

- Run log 1: `/home/kery-qi/yf/gpac/row-validation-output/case-015/runs/20260603T033510Z.stderr.txt`
- Run JSON 1: `/home/kery-qi/yf/gpac/row-validation-output/case-015/runs/20260603T033510Z.run.json`
- Exit code 1: `134`
- Run log 2: `/home/kery-qi/yf/gpac/row-validation-output/case-015/runs/20260603T033521Z.stderr.txt`
- Run JSON 2: `/home/kery-qi/yf/gpac/row-validation-output/case-015/runs/20260603T033521Z.run.json`
- Exit code 2: `134`
- Sanitizer kind: ASan
- Relevant excerpt:

```text
ERROR: AddressSanitizer: stack-buffer-overflow
READ of size 85899345900
#1 in stbl_RemoveChunk /home/kery-qi/yf/gpac/src/isomedia/stbl_write.c:1332:3
#2 in main /home/kery-qi/yf/gpac/row-validation-output/case-015/pocs/stbl_remove_chunk_underflow_harness.c:45:16
```

- Relevant source frame: `src/isomedia/stbl_write.c:1332` executes `memmove(&stsc->entries[sampleNumber-1], &stsc->entries[sampleNumber], sizeof(GF_StscEntry)*(stsc->nb_entries-sampleNumber));`
- Source link: `/home/kery-qi/yf/gpac/src/isomedia/stbl_write.c:1332`

## Reasoning

The harness constructs the smallest `GF_SampleTableBox` state needed to reach `stbl_RemoveChunk` with `nb_samples == 1`, `sampleNumber == 2`, and `stsc->nb_entries == 1`. At `src/isomedia/stbl_write.c:1332`, both operands are `u32`, so `stsc->nb_entries - sampleNumber` wraps from `1 - 2` to `0xffffffff`. That wrapped count is multiplied by `sizeof(GF_StscEntry)`, creating the ASan-observed `memmove` read size of `85899345900`.

The sanitizer diagnostic is reproducible in two captured runs and its stack points directly to the suspected function and source line. This validates the CSV row's integer-overflow hypothesis as a sanitizer-detectable memory safety failure in the library implementation.

## Limitations

This validation uses a library harness against the sanitizer-built library archive and does not demonstrate a complete MP4 file or command-line executable input that reaches the same malformed internal state. The public `gf_isom_remove_sample` path calls `unpack_track()` before this routine, which may normalize valid sample tables before removal. The verdict is therefore scoped to the sanitizer-confirmed internal library routine and crafted sample-table state used by the PoC.

## Remediation Hint

Before the `memmove` at `src/isomedia/stbl_write.c:1332`, reject any case where `sampleNumber == 0` or `sampleNumber > stsc->nb_entries`, and perform the same bound checks before subtracting `nb_samples` from `stsc->nb_entries` or chunk-offset entry counts.
