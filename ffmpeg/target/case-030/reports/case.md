# case-030 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: UBSan signed integer overflow in `mov_build_index`.
- Reason: A crafted MOV/MP4 edit list makes `current_dts` equal to `INT64_MAX`; the next STTS duration increment overflows signed `int64_t` at `libavformat/mov.c:4613`.

## Target

- Repository: `/home/kery-qi/yf/ffmpeg`
- Commit: `eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75`
- Worktree dirty at init: true
- Binary directory: `/home/kery-qi/yf/ffmpeg/build`
- Confirming executable: `/home/kery-qi/yf/ffmpeg/build/ffprobe`
- Confirming executable SHA-256: `e0d6861f026252d854518b737fddc62612d30076cd7ed1920fd45be6b5d35278`
- Sanitizer family: AddressSanitizer and UndefinedBehaviorSanitizer build; confirmation is from UBSan.
- Build configuration excerpt: `-fsanitize=address,undefined`, debug info enabled, frame pointers enabled.

## Validation Mode

- Mode: executable-poc
- Mode reason: `libavformat/mov.c` is linked into the sanitizer-built FFmpeg command-line tools, and the MOV demuxer path is reachable by running `ffprobe` on a local media file.
- Confirming target: `/home/kery-qi/yf/ffmpeg/build/ffprobe`
- Auxiliary harness used: no

## Harness Details

- Harness used: no
- Harness necessity: not applicable; the executable can parse the crafted MOV/MP4 input directly.
- Related library: `libavformat`
- Related library API/entrypoint: executable run reaches `avformat_open_input`, `mov_read_header`, `mov_read_trak`, and then `mov_build_index`.
- Harness design rationale: not applicable
- Harness evidence role: not applicable

## Workspace

- Output directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030`
- Workspace directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/workspace`
- Build directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/build`
- PoC directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/pocs`
- Input directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/inputs`
- Run directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/runs`
- Artifact directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/artifacts`
- Shared read-only artifacts: source checkout `/home/kery-qi/yf/ffmpeg` and sanitizer build directory `/home/kery-qi/yf/ffmpeg/build`

## Case

- ID: `case-030`
- File: `libavformat/mov.c`
- Function: `mov_build_index`
- Type: Integer Overflow
- User-provided notes: CSV row 30 only

## PoC

- Generator: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/pocs/make_mov_case030.py`
- Run script: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/pocs/run_ffprobe_case030.sh`
- Confirming input: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/inputs/case030-elst-overflow.mp4`
- Confirming input SHA-256: `c4f3ec32cccf99d0f1019b94d06f5a6cee4cd9e8d08338b7f1b49702f69429f7`
- Command:

```bash
python3 /home/kery-qi/.codex/skills/sanitizer-vuln-validator/scripts/validate_case.py run \
  --out /home/kery-qi/yf/ffmpeg/row-validation-output/case-030 \
  --cwd /home/kery-qi/yf/ffmpeg/row-validation-output/case-030 \
  --timeout 10 \
  -- /home/kery-qi/yf/ffmpeg/row-validation-output/case-030/pocs/run_ffprobe_case030.sh elst-overflow
```

- Executed command inside the run script:

```bash
/home/kery-qi/yf/ffmpeg/build/ffprobe -advanced_editlist 0 -v trace \
  -show_entries format=duration,bit_rate -of default=nw=1:nk=1 \
  /home/kery-qi/yf/ffmpeg/row-validation-output/case-030/inputs/case030-elst-overflow.mp4
```

- Working directory: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030`
- Environment: sanitizer defaults captured in run JSON, including `UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1`
- Timeout: 10 seconds

## Evidence

- Confirming run 1: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/runs/20260603T114934Z.run.json`
- Confirming stderr 1: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/runs/20260603T114934Z.stderr.txt`
- Confirming run 2: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/runs/20260603T114948Z.run.json`
- Confirming stderr 2: `/home/kery-qi/yf/ffmpeg/row-validation-output/case-030/runs/20260603T114948Z.stderr.txt`
- Run count captured: 3 total validator runs; 2 confirming UBSan runs for the `elst-overflow` variant.
- Exit code: `-6` for both confirming runs.
- Sanitizer kind: UBSan
- Relevant excerpt:

```text
src/libavformat/mov.c:4613:29: runtime error: signed integer overflow: 9223372036854775807 + 1 cannot be represented in type 'int64_t' (aka 'long')
SUMMARY: UndefinedBehaviorSanitizer: undefined-behavior src/libavformat/mov.c:4613:29
```

- Relevant stack/source frames:

```text
#0 mov_build_index /home/kery-qi/yf/ffmpeg/build/src/libavformat/mov.c:4613:29
#1 mov_read_trak /home/kery-qi/yf/ffmpeg/build/src/libavformat/mov.c:4968:5
#2 mov_read_default /home/kery-qi/yf/ffmpeg/build/src/libavformat/mov.c:8753:23
#3 mov_read_moov /home/kery-qi/yf/ffmpeg/build/src/libavformat/mov.c:1441:16
#4 mov_read_header /home/kery-qi/yf/ffmpeg/build/src/libavformat/mov.c:9583:20
#5 avformat_open_input /home/kery-qi/yf/ffmpeg/build/src/libavformat/demux.c:304:20
#6 open_input_file /home/kery-qi/yf/ffmpeg/build/src/fftools/ffprobe.c:3856:16
```

- Source linkage: local source `/home/kery-qi/yf/ffmpeg/libavformat/mov.c:4472` assigns `sc->time_offset` from the edit list, `/home/kery-qi/yf/ffmpeg/libavformat/mov.c:4475` sets `current_dts = -sc->time_offset` when `advanced_editlist` is disabled, and `/home/kery-qi/yf/ffmpeg/libavformat/mov.c:4613` performs the overflowing increment.

## Reasoning

The PoC is a small MOV/MP4 file with a version 1 `elst` atom whose first empty edit has duration `INT64_MAX`, followed by a normal media edit starting at time zero. With movie and media timescales both set to 1 and `-advanced_editlist 0`, `mov_build_index` computes `sc->time_offset` as `0 - INT64_MAX`, then negates it into `current_dts == INT64_MAX`. The sample table contains one sample and an STTS duration of 1, so index construction reaches `current_dts += sc->stts_data[stts_index].duration` and UBSan reports the signed overflow. The stack points directly to the suspected function and file, and the same command reproduced twice.

## Limitations

- The confirming command uses the MOV demuxer option `-advanced_editlist 0`; the default build option is `advanced_editlist=1`, which routes through different edit-list handling.
- The generated file is intentionally minimal and uses an unknown video codec description, but the overflow occurs during header/index construction before codec decoding is needed.
- The first baseline/stress run pair was started concurrently and one timestamped run log was overwritten by the validator's second-level filename granularity; the two confirming runs were rerun sequentially and have distinct logs.

## Remediation Hint

Clamp or reject edit-list derived DTS offsets before assigning `current_dts`, and use checked/saturating addition when adding STTS durations in `mov_build_index`. In particular, guard `current_dts + sc->stts_data[stts_index].duration` against exceeding `INT64_MAX` before the addition.
