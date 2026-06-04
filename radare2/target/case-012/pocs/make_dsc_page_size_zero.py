#!/usr/bin/env python3
import hashlib
import struct
import sys
from pathlib import Path


def put(data, offset, fmt, *values):
    data[offset:offset + struct.calcsize(fmt)] = struct.pack(fmt, *values)


def main():
    if len(sys.argv) != 2:
        raise SystemExit(f"usage: {sys.argv[0]} OUTPUT")

    out = Path(sys.argv[1])
    data = bytearray(0x1000)

    header_size = 0x140
    mapping_with_slide_offset = 0x200
    slide_info_offset = 0x300
    slide_info_size = 0x2a

    data[0:16] = b"dyld_v1   arm64\0"
    put(data, 0x10, "<I", header_size)
    put(data, 0x14, "<I", 0)
    put(data, 0x28, "<Q", 0x1000)
    put(data, 0x30, "<Q", 0)
    put(data, 0x38, "<Q", 0)
    put(data, 0x40, "<Q", 0)
    put(data, 0x138, "<I", mapping_with_slide_offset)
    put(data, 0x13c, "<I", 1)

    # cache_mapping_slide: address, size, fileOffset, slideInfoOffset,
    # slideInfoSize, flags, maxProt, initProt.
    put(
        data,
        mapping_with_slide_offset,
        "<QQQQQQII",
        0,
        0x1000,
        0,
        slide_info_offset,
        slide_info_size,
        0,
        1,
        1,
    )

    # cache_slide2_t with page_size intentionally set to zero. The parser
    # accepts it and rebase_bytes_v2 divides by it during the first read.
    put(data, slide_info_offset, "<IIIIIIQQ", 2, 0, 0x28, 1, 0, 0, 0xF0, 0)
    put(data, slide_info_offset + 0x28, "<H", 0)

    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(data)
    print(f"{out} sha256={hashlib.sha256(data).hexdigest()} size={len(data)}")


if __name__ == "__main__":
    main()
