#!/usr/bin/env python3
from pathlib import Path

out = Path(__file__).resolve().parents[1] / "inputs" / "tiny_2x2.yuv"
out.parent.mkdir(parents=True, exist_ok=True)

# 2x2, 8-bit, default YUV plane interlace with 4:1:1 sampling:
# 4 luma bytes, one U byte, one V byte.
out.write_bytes(bytes([0x10, 0x40, 0x80, 0xF0, 0x80, 0x80]))
print(out)
