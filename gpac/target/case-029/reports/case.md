# case-029 - sanitizer validation report

## Verdict

- Status: confirmed
- Sanitizer evidence: LeakSanitizer reported leaked OINF allocations in two reproducible runs.
- Reason: `naludmx_set_hevc_oinf` allocates a `GF_OperatingPointsInformation` entry at `src/filters/reframe_nalu.c:931`; when the later `LHEVC_ProfileTierLevel` allocation at line 943 fails, line 944 returns `GF_OUT_OF_MEM` without calling `gf_isom_oinf_del_entry(oinf)`.

## Target

- Repository: /home/kery-qi/yf/gpac
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Worktree dirty at init: True
- Binary: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc
- Confirming shared object: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Binary SHA-256: gpac executable `0e6034a3212b280de7f1c1b2d46e7cba27ce8ef89c19ccc7232a981acb121229`; libgpac `37115128b6a245bf316e8f4039b4b1553306068083b68a2f9c3a63d7375f5e84`
- Sanitizer family: ASan with LeakSanitizer

## Validation Mode

- Mode: library-harness
- Mode reason: The suspected function is private filter code inside sanitizer-built `libgpac.so.16.16.0`, and the supplied target path is a sanitizer executable tree containing that library. A case-local harness was used to execute the existing sanitizer-built library function at its local symbol address and inject the allocation failure needed to reach the leak path.
- Confirming target: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Auxiliary harness used: no; the harness is the confirming library-mode PoC.

## Harness Details

- Harness used: yes
- Harness necessity: The leak is on an out-of-memory branch after OINF allocation. There is no practical CLI input that deterministically makes only the `LHEVC_ProfileTierLevel` allocation fail while preserving prior allocations, so a local harness injects that allocator failure.
- Related library: /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc/libgpac.so.16.16.0
- Related library API/entrypoint: Local function `naludmx_set_hevc_oinf` in `src/filters/reframe_nalu.c`, reached by computing `libgpac` base plus symbol offset `0x1c70b28`.
- Harness design rationale: The harness builds a minimal `GF_NALUDmxCtx` with one HEVC VPS entry whose extension is present, sets `max_layers = 2` and `num_profile_tier_level = 1`, then interposes `gf_malloc` only for the compiled allocation call returning from offset `0x1c710f1`. This forces line 943 to fail after line 931 has allocated the OINF container and its lists.
- Harness evidence role: Confirming evidence. It executes the sanitizer-built `libgpac` code, not a recompiled copy of the target function.

## Workspace

- Output directory: /home/kery-qi/yf/gpac/row-validation-output/case-029
- Workspace directory: /home/kery-qi/yf/gpac/row-validation-output/case-029/workspace
- Build directory: /home/kery-qi/yf/gpac/row-validation-output/case-029/build
- PoC directory: /home/kery-qi/yf/gpac/row-validation-output/case-029/pocs
- Input directory: /home/kery-qi/yf/gpac/row-validation-output/case-029/inputs
- Run directory: /home/kery-qi/yf/gpac/row-validation-output/case-029/runs
- Artifact directory: /home/kery-qi/yf/gpac/row-validation-output/case-029/artifacts
- Shared read-only artifacts: /home/kery-qi/yf/gpac source tree and /home/kery-qi/yf/gpac/build/sanitizer/bin/gcc sanitizer target tree

## Case

- ID: case-029
- File: src/filters/reframe_nalu.c
- Function: naludmx_set_hevc_oinf
- Type: Memory Leak
- Notes: CSV row only identified the file, function, id, and vulnerability type.

## PoC

- Files: /home/kery-qi/yf/gpac/row-validation-output/case-029/pocs/oinf_oom_harness.c; /home/kery-qi/yf/gpac/row-validation-output/case-029/pocs/run_oinf_oom_harness.sh; /home/kery-qi/yf/gpac/row-validation-output/case-029/pocs/empty.lsan.supp
- Harness binary: /home/kery-qi/yf/gpac/row-validation-output/case-029/build/oinf_oom_harness
- Build command: `gcc -DGPAC_HAVE_CONFIG_H -I/home/kery-qi/yf/gpac/build/sanitizer -I/home/kery-qi/yf/gpac/include -I/home/kery-qi/yf/gpac -fsanitize=address,undefined -g -O1 /home/kery-qi/yf/gpac/row-validation-output/case-029/pocs/oinf_oom_harness.c -L/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -Wl,-rpath,/home/kery-qi/yf/gpac/build/sanitizer/bin/gcc -lgpac -ldl -o /home/kery-qi/yf/gpac/row-validation-output/case-029/build/oinf_oom_harness`
- Command: `/home/kery-qi/yf/gpac/row-validation-output/case-029/pocs/run_oinf_oom_harness.sh`
- Working directory: /home/kery-qi/yf/gpac/row-validation-output/case-029
- Environment: run script sets `LD_LIBRARY_PATH` to the sanitizer target tree and requests `ASAN_OPTIONS=detect_leaks=1:halt_on_error=0:abort_on_error=0:allocator_may_return_null=1:symbolize=1`, `LSAN_OPTIONS=exitcode=23:report_objects=1:suppressions=/home/kery-qi/yf/gpac/row-validation-output/case-029/pocs/empty.lsan.supp`. The helper runner also records its default sanitizer variables in each run JSON.
- Timeout: 10 seconds

## Evidence

- Confirming run logs: /home/kery-qi/yf/gpac/row-validation-output/case-029/runs/20260603T094924Z.stderr.txt and /home/kery-qi/yf/gpac/row-validation-output/case-029/runs/20260603T094943Z.stderr.txt
- Exit code: 23 for both confirming runs
- Sanitizer kind: LeakSanitizer via AddressSanitizer
- Relevant excerpt: `harness: forcing gf_malloc(16) to fail`; `harness: naludmx_set_hevc_oinf returned -2`; `ERROR: LeakSanitizer: detected memory leaks`; `SUMMARY: AddressSanitizer: 80 byte(s) leaked in 4 allocation(s).`
- Relevant stack/source frames: direct leak allocation at `naludmx_set_hevc_oinf /home/kery-qi/yf/gpac/src/filters/reframe_nalu.c:931`, called by harness main at `pocs/oinf_oom_harness.c:230`. The forced failed allocation corresponds to `LHEVC_ProfileTierLevel` allocation at `src/filters/reframe_nalu.c:943`, after which line 944 returns `GF_OUT_OF_MEM`.
- Run count: 3 captured runs total. The first was an exploratory harness run that reached a null output PID and is not used as confirming evidence. The two later runs are confirming LSan reproductions.

## Reasoning

The function creates `oinf` with `gf_isom_oinf_new_entry()` and then populates profile-tier-level, operating-point, and dependency-layer lists. In the profile-tier-level loop, `GF_SAFEALLOC(lhevc_ptl, LHEVC_ProfileTierLevel)` can fail. The code immediately returns `GF_OUT_OF_MEM` and does not free `oinf` or its three lists. The harness drives exactly this branch by failing only the compiled allocation call for `lhevc_ptl`, and LSan reports the direct `oinf` allocation from line 931 plus indirect list allocations as leaked. The result is reproducible across two runs.

## Limitations

This is an allocation-failure-path leak, so the PoC uses deterministic local allocator fault injection instead of a natural media-file input. The harness validates the sanitizer-built library function from the supplied target tree; it does not prove that a normal command-line import can naturally exhaust memory at the same allocation with attacker-controlled input.

## Remediation Hint

Before each `GF_OUT_OF_MEM` return after `oinf` has been allocated, call `gf_isom_oinf_del_entry(oinf)` or route all post-allocation failures through a common cleanup label. The same cleanup pattern should cover failures for `lhevc_ptl`, `op`, `dep`, bitstream creation, and content extraction.
