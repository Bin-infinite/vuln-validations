#!/usr/bin/env python3
import struct
import sys


def box(kind, payload=b""):
    return struct.pack(">I4s", 8 + len(payload), kind.encode("ascii")) + payload


def fullbox(kind, payload=b"", version=0, flags=0):
    vf = struct.pack(">B", version) + flags.to_bytes(3, "big")
    return box(kind, vf + payload)


def u32(*values):
    return b"".join(struct.pack(">I", value) for value in values)


def main():
    out = sys.argv[1]
    ftyp = box("ftyp", b"isom" + u32(0) + b"isomiso6")

    mvhd_payload = u32(0, 0, 600, 0)
    mvhd_payload += u32(0x00010000) + struct.pack(">H", 0x0100) + b"\x00" * 10
    mvhd_payload += u32(0x00010000, 0, 0, 0, 0x00010000, 0, 0, 0, 0x40000000)
    mvhd_payload += u32(0, 0, 0, 0, 0, 0, 2)
    mvhd = fullbox("mvhd", mvhd_payload)

    tkhd_payload = u32(0, 0, 1, 0, 0)
    tkhd_payload += u32(0, 0)
    tkhd_payload += struct.pack(">HHHH", 0, 0, 0, 0)
    tkhd_payload += u32(0x00010000, 0, 0, 0, 0x00010000, 0, 0, 0, 0x40000000)
    tkhd_payload += u32(0, 0)
    tkhd = fullbox("tkhd", tkhd_payload, flags=1)

    extl = fullbox("extl", u32(1, 0, 1000))
    extk = box("extk", tkhd + extl)
    trex = fullbox("trex", u32(1, 1, 0, 0, 0))
    mvex = box("mvex", trex)
    moov = box("moov", mvhd + extk + mvex)

    with open(out, "wb") as f:
        f.write(ftyp + moov)


if __name__ == "__main__":
    main()
