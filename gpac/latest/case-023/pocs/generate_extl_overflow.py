#!/usr/bin/env python3
import os
import struct
from pathlib import Path


OUT = Path(__file__).resolve().parents[1] / "inputs" / "extl_name_size_wrap.mp4"


def box32(typ, payload):
    return struct.pack(">I4s", len(payload) + 8, typ) + payload


def box64_header(typ, size):
    return struct.pack(">I4sQ", 1, typ, size)


def main():
    OUT.parent.mkdir(parents=True, exist_ok=True)

    location_size = 0xFFFFFFFF
    extl_size = 16 + 4 + 12 + location_size
    extk_size = 16 + extl_size
    moov_size = 16 + extk_size

    ftyp = box32(b"ftyp", b"isom" + struct.pack(">I", 0) + b"isomiso2")
    prefix = b"".join(
        [
            ftyp,
            box64_header(b"moov", moov_size),
            box64_header(b"extk", extk_size),
            box64_header(b"extl", extl_size),
            struct.pack(">I", 0),          # version and flags
            struct.pack(">I", 1),          # referenced_track_ID
            b"vide",                       # referenced_handler_type
            struct.pack(">I", 1000),       # media_timescale
        ]
    )

    total_size = len(ftyp) + moov_size
    with OUT.open("wb") as f:
        f.write(prefix)
        f.truncate(total_size)

    stat = OUT.stat()
    blocks = getattr(stat, "st_blocks", 0) * 512
    print(f"wrote {OUT}")
    print(f"logical_size={stat.st_size}")
    print(f"allocated_size={blocks}")
    print(f"extl_size=0x{extl_size:x}")
    print(f"location_size=0x{location_size:x}")


if __name__ == "__main__":
    main()
