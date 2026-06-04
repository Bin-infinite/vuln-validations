# Sanitizer Validation Run Summary

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Binary: /home/kery-qi/yf/imagemagick/build/utilities
- Binary SHA-256: None
- Case: case-026
- File: coders/tiff.c
- Function: TIFFWritePhotoshopLayers
- Type: Memory Leak
- Runs: 4
- Sanitizer detected: UBSan, ASan, LSan
