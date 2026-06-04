# case-001 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: ASan heap-buffer-overflow in `lsr_read_id`
- Reason: A minimal LASeR decoder harness reliably triggers an AddressSanitizer heap-buffer-overflow when `lsr_read_id` calls `atoi(str_id)` after unconditionally advancing past `#` and one more byte in a short XMLRI string.

## Target

- Repository: `/home/kery-qi/yf/gpac`
- Commit: `1d334557b18021a3aef3d17e1e72a0808d3e4e46`
- Worktree dirty at init: `true`
- User-provided sanitizer binary path: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc`
- User-provided path type: directory containing sanitizer-built GPAC artifacts
- Confirming library: `/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0`
- Confirming library SHA-256: `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Related sanitizer executables present: `MP4Box` SHA-256 `c6a3a2f18c4fffb88753101cb0bf364a2596f7617a0ca8dc4eb23e0856de5a9f`, `gpac` SHA-256 `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`
- Sanitizer family: ASan and UBSan build; confirming diagnostic is ASan

## Validation Mode

- Mode: library-harness
- Mode reason: `lsr_read_id` is a static helper inside the LASeR decoder implementation, and the reachable supported entrypoint is the exported libgpac decoder API: `gf_laser_decoder_configure_stream` followed by `gf_laser_decode_au`.
- Confirming target: `/home/kery-qi/yf/gpac/row-validation-output/case-001/build/lsr_read_id_poc`, dynamically linked to the sanitizer-built `libgpac.so.16.16.0`.
- Auxiliary harness used: the harness is the confirming library harness, not an executable-contained proof. The provided `gcc` path is a sanitizer build directory, not a single executable file.

## Workspace

- Output directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001`
- Workspace directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001/workspace`
- Build directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001/build`
- PoC directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001/pocs`
- Input directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001/inputs`
- Run directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001/runs`
- Artifact directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001/artifacts`
- Shared read-only artifacts: repository source and sanitizer build under `/home/kery-qi/yf/gpac/build/sanitizer`

## Case

- ID: `case-001`
- File: `src/laser/lsr_dec.c`
- Function: `lsr_read_id`
- Type: `Out-of-bounds Read`
- User-provided notes: none

## PoC

- Harness source: `/home/kery-qi/yf/gpac/row-validation-output/case-001/pocs/lsr_read_id_poc.c`
- Harness SHA-256: `6a9b34e385699577c8a1bba2f70f99d52775e17b1cfea824ab0fe7e752aec976`
- Harness binary: `/home/kery-qi/yf/gpac/row-validation-output/case-001/build/lsr_read_id_poc`
- Harness binary SHA-256: `6964e8efffc8a6f5a30d256c4f6f017157e183f4b8d671179eae128b1d996715`
- Generated decoder config: `/home/kery-qi/yf/gpac/row-validation-output/case-001/inputs/case-001-dsi.bin`, 7 bytes, SHA-256 `a5135c7253e28c6187f4e25f1dee86947c8fe4c201d43a4a0a319022d3b298fa`
- Generated access unit 1: `/home/kery-qi/yf/gpac/row-validation-output/case-001/inputs/case-001-au1.lsr`, 20 bytes, SHA-256 `4aaf8b855fd870994d104f62645a0868da3eb88659f6b2198849e8c90ae47120`
- Generated access unit 2: `/home/kery-qi/yf/gpac/row-validation-output/case-001/inputs/case-001-au2.lsr`, 18 bytes, SHA-256 `0eca252f436fb47f4961d46340575ede01f82c47c41df2cc1a6427ff649db158`
- Build command:

```bash
clang -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover -DGPAC_HAVE_CONFIG_H -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include /home/kery-qi/yf/gpac/row-validation-output/case-001/pocs/lsr_read_id_poc.c -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -lgpac -lm -lGL -lGLU -lX11 -lz -lssl -lcrypto -ljpeg -lpng16 -llzma -lpthread -o /home/kery-qi/yf/gpac/row-validation-output/case-001/build/lsr_read_id_poc
```

- Confirming command:

```bash
bash -lc 'ASAN_OPTIONS=detect_leaks=0:abort_on_error=1:symbolize=1 UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1 LD_LIBRARY_PATH=/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc /home/kery-qi/yf/gpac/row-validation-output/case-001/build/lsr_read_id_poc /home/kery-qi/yf/gpac/row-validation-output/case-001/inputs'
```

- Working directory: `/home/kery-qi/yf/gpac/row-validation-output/case-001`
- Timeout: 20 seconds
- Captured environment defaults: recorded in each `runs/*.run.json`; leak detection was disabled to keep the report focused on the OOB read.

## Evidence

- Run count: 2
- Run 1 JSON: `/home/kery-qi/yf/gpac/row-validation-output/case-001/runs/20260603T030403Z.run.json`
- Run 1 stderr: `/home/kery-qi/yf/gpac/row-validation-output/case-001/runs/20260603T030403Z.stderr.txt`
- Run 1 exit code: `-6`
- Run 2 JSON: `/home/kery-qi/yf/gpac/row-validation-output/case-001/runs/20260603T030424Z.run.json`
- Run 2 stderr: `/home/kery-qi/yf/gpac/row-validation-output/case-001/runs/20260603T030424Z.stderr.txt`
- Run 2 exit code: `-6`
- Sanitizer kind: ASan
- Relevant sanitizer excerpt:

```text
ERROR: AddressSanitizer: heap-buffer-overflow
READ of size 1 at 0x5020000010f2 thread T0
#2 ... in atoi /usr/include/stdlib.h:483:16
#3 ... in lsr_read_id /home/kery-qi/yf/gpac/src/laser/lsr_dec.c:796:24
0x5020000010f2 is located 0 bytes after 2-byte region [0x5020000010f0,0x5020000010f2)
```

- Top relevant stack frames:

```text
atoi
lsr_read_id src/laser/lsr_dec.c:796
lsr_read_rect src/laser/lsr_dec.c:4051
lsr_read_update_content_model src/laser/lsr_dec.c:4824
lsr_read_add_replace_insert src/laser/lsr_dec.c:5748
lsr_read_command_list src/laser/lsr_dec.c:5993
lsr_decode_laser_unit src/laser/lsr_dec.c:6261
gf_laser_decode_au src/laser/lsr_dec.c:196
main pocs/lsr_read_id_poc.c:301
```

- Allocation stack for the short string:

```text
lsr_read_byte_align_string src/laser/lsr_dec.c:520
lsr_read_any_uri src/laser/lsr_dec.c:645
lsr_read_update_value src/laser/lsr_dec.c:5203
lsr_read_add_replace_insert src/laser/lsr_dec.c:5564
```

## Reasoning

The PoC first decodes a valid LASeR scene with a `<use>` node whose binary IDREF targets a node ID that does not exist yet. `lsr_read_codec_IDREF` stores that unresolved reference in `lsr->deferred_hrefs`. The second access unit replaces the same `xlink:href` XMLRI with the short string `"#"` through the LASeR replace command path, leaving the pointer in `deferred_hrefs`. The same second access unit then inserts a `<rect>` node with ID 2. During this new node ID read, `lsr_read_id` iterates `deferred_hrefs`, sees the short string, advances past the optional `#`, advances one more byte for the assumed `N`, and calls `atoi` at the byte after the two-byte heap allocation (`"#\0"`). ASan reports a heap-buffer-overflow at `src/laser/lsr_dec.c:796`.

This validates the reported out-of-bounds read because the sanitizer diagnostic is reproducible, the stack reaches the suspected function directly, and the allocation stack shows the attacker-controlled short string was produced by the LASeR update value path before `lsr_read_id` consumed it.

## Limitations

The confirmation uses the exported library decoder API rather than packaging the same bytes into an MP4/SAF file and running `MP4Box` or `gpac`. This is appropriate for this case because the vulnerable code is library decoder code and the user-provided sanitizer path is a build directory containing `libgpac.so`. The report does not claim a higher-level container or CLI-only trigger.

## Remediation Hint

In `lsr_read_id`, validate the deferred href string before skipping characters. Only parse strings that actually match the generated unresolved-ID format (`#?N[0-9]+`), and either ignore or remove malformed entries from `deferred_hrefs`. Also consider removing an XMLRI from `deferred_hrefs` when a LASeR update replaces that XMLRI with a plain URI string.
