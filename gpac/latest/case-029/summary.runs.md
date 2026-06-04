# Sanitizer Validation Run Summary

- Repository: /tmp/gpac-latest-wt
- Commit: 1d334557b18021a3aef3d17e1e72a0808d3e4e46
- Binary: /tmp/gpac-latest-wt/bin/gcc
- Binary SHA-256: None
- Case: case-029
- File: src/filters/reframe_nalu.c
- Function: naludmx_set_hevc_oinf
- Type: Memory Leak
- Runs: 3
- Sanitizer detected: UBSan, ASan, LSan
