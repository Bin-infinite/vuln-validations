# Sanitizer Validation Run Summary

- Repository: /home/kery-qi/yf/imagemagick
- Commit: 3fcd081c0278427fc0e8ac40ef75c0a1537792f7
- Binary: /home/kery-qi/yf/imagemagick/build/utilities/magick
- Binary SHA-256: 6989c4557b4efbaddcd0c76865d5bca8e6b3597dd05c34991056a5aa5a1307e4
- Case: case-015
- File: coders/tiff.c
- Function: WriteTIFFImage
- Type: Memory Leak
- Runs: 4
- Sanitizer detected: UBSan, ASan, LSan
