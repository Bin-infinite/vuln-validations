# Sanitizer Validation Run Summary

- Repository: /home/kery-qi/yf/ffmpeg
- Commit: eaddd1d7140bab19e5a4403d3c0f61fe5f59cb75
- Binary: /home/kery-qi/yf/ffmpeg/build
- Binary SHA-256: None
- Case: case-023
- File: libavformat/iamf_writer.c
- Function: write_parameter_block
- Type: Memory Leak
- Runs: 3
- Sanitizer detected: ASan, LSan
