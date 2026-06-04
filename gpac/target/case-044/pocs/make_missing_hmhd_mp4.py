#!/usr/bin/env python3
import struct
import sys


def box(name, payload=b""):
    return struct.pack(">I4s", 8 + len(payload), name.encode("ascii")) + payload


def full_box(name, version=0, flags=0, payload=b""):
    return box(name, bytes([version]) + flags.to_bytes(3, "big") + payload)


def mvhd():
    payload = (
        struct.pack(">IIII", 0, 0, 1000, 0)
        + struct.pack(">I", 0x00010000)
        + struct.pack(">H", 0x0100)
        + b"\x00\x00"
        + b"\x00" * 8
        + struct.pack(">9I", 0x00010000, 0, 0, 0, 0x00010000, 0, 0, 0, 0x40000000)
        + b"\x00" * 24
        + struct.pack(">I", 2)
    )
    return full_box("mvhd", payload=payload)


def tkhd():
    payload = (
        struct.pack(">IIIII", 0, 0, 1, 0, 0)
        + b"\x00" * 8
        + struct.pack(">hhhh", 0, 0, 0, 0)
        + struct.pack(">9I", 0x00010000, 0, 0, 0, 0x00010000, 0, 0, 0, 0x40000000)
        + struct.pack(">II", 0, 0)
    )
    return full_box("tkhd", flags=0x000007, payload=payload)


def mdhd():
    payload = struct.pack(">IIIIHh", 0, 0, 90000, 0, 0x55C4, 0)
    return full_box("mdhd", payload=payload)


def hdlr():
    name = b"GPAC malformed hint track\x00"
    payload = struct.pack(">I4sIII", 0, b"hint", 0, 0, 0) + name
    return full_box("hdlr", payload=payload)


def minf_without_info_header():
    dref_payload = struct.pack(">I", 1) + full_box("url ", flags=1)
    dinf = box("dinf", full_box("dref", payload=dref_payload))
    stbl = box(
        "stbl",
        full_box("stsd", payload=struct.pack(">I", 0))
        + full_box("stts", payload=struct.pack(">I", 0))
        + full_box("stsc", payload=struct.pack(">I", 0))
        + full_box("stsz", payload=struct.pack(">II", 0, 0))
        + full_box("stco", payload=struct.pack(">I", 0)),
    )
    return box("minf", dinf + stbl)


def main():
    if len(sys.argv) != 2:
        raise SystemExit("usage: make_missing_hmhd_mp4.py OUTPUT.mp4")
    ftyp = box("ftyp", b"isom" + struct.pack(">I", 0x200) + b"isomiso2mp41")
    trak = box("trak", tkhd() + box("mdia", mdhd() + hdlr() + minf_without_info_header()))
    moov = box("moov", mvhd() + trak)
    with open(sys.argv[1], "wb") as f:
        f.write(ftyp + moov)


if __name__ == "__main__":
    main()
