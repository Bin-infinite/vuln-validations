#!/usr/bin/env python3
import struct
import sys
from pathlib import Path


def be32(value):
    return struct.pack(">I", value & 0xffffffff)


def atom(tag, payload):
    return be32(len(payload) + 8) + tag.encode("ascii") + payload


def full_atom(tag, payload, version=0, flags=0):
    return atom(tag, bytes([version]) + flags.to_bytes(3, "big") + payload)


def matrix():
    return b"".join(
        be32(x)
        for x in (
            0x00010000, 0, 0,
            0, 0x00010000, 0,
            0, 0, 0x40000000,
        )
    )


def mvhd(movie_timescale=1, duration=1):
    payload = (
        be32(0) + be32(0) +
        be32(movie_timescale) + be32(duration) +
        be32(0x00010000) + struct.pack(">H", 0x0100) + b"\0" * 10 +
        matrix() +
        b"\0" * 24 +
        be32(2)
    )
    return full_atom("mvhd", payload)


def tkhd(duration=1):
    payload = (
        be32(0) + be32(0) +
        be32(1) + be32(0) + be32(duration) +
        b"\0" * 8 +
        struct.pack(">hhhh", 0, 0, 0, 0) +
        matrix() +
        be32(0) + be32(0)
    )
    return full_atom("tkhd", payload, flags=0x000007)


def mdhd(timescale, duration):
    payload = (
        be32(0) + be32(0) +
        be32(timescale) + be32(duration) +
        struct.pack(">HH", 0x55c4, 0)
    )
    return full_atom("mdhd", payload)


def hdlr(kind="vide"):
    payload = be32(0) + kind.encode("ascii") + b"\0" * 12 + b"case030\0"
    return full_atom("hdlr", payload)


def vmhd():
    return full_atom("vmhd", struct.pack(">HHHH", 0, 0, 0, 0), flags=1)


def stts(sample_count, duration):
    payload = be32(1) + be32(sample_count) + be32(duration)
    return full_atom("stts", payload)


def stsc(samples_per_chunk):
    payload = be32(1) + be32(1) + be32(samples_per_chunk) + be32(1)
    return full_atom("stsc", payload)


def stsz(sample_size, sample_count):
    payload = be32(sample_size) + be32(sample_count)
    return full_atom("stsz", payload)


def stco(offset=0):
    payload = be32(1) + be32(offset)
    return full_atom("stco", payload)


def elst_empty_then_start(empty_duration):
    payload = (
        be32(2) +
        struct.pack(">QqI", empty_duration, -1, 0x00010000) +
        struct.pack(">QqI", 1, 0, 0x00010000)
    )
    return full_atom("elst", payload, version=1)


def make(sample_size, sample_count, timescale, duration, sample_duration, with_elst=False):
    stbl = atom("stbl", b"".join((
        stts(sample_count, sample_duration),
        stsc(sample_count),
        stsz(sample_size, sample_count),
        stco(0),
    )))
    minf = atom("minf", vmhd() + stbl)
    mdia = atom("mdia", mdhd(timescale, duration) + hdlr("vide") + minf)
    edts = atom("edts", elst_empty_then_start(0x7fffffffffffffff)) if with_elst else b""
    trak = atom("trak", tkhd(duration) + edts + mdia)
    moov = atom("moov", mvhd(1, duration) + trak)
    ftyp = atom("ftyp", b"isom" + be32(0) + b"isomiso2")
    return ftyp + moov


def main():
    out = Path(sys.argv[1])
    variant = sys.argv[2] if len(sys.argv) > 2 else "stress"
    if variant == "baseline":
        data = make(sample_size=1, sample_count=1, timescale=1, duration=1, sample_duration=1)
    elif variant == "stress":
        data = make(
            sample_size=0x3fffffff,
            sample_count=2,
            timescale=0x7fffffff,
            duration=1,
            sample_duration=1,
        )
    elif variant == "elst-overflow":
        data = make(
            sample_size=1,
            sample_count=1,
            timescale=1,
            duration=1,
            sample_duration=1,
            with_elst=True,
        )
    else:
        raise SystemExit(f"unknown variant: {variant}")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(data)


if __name__ == "__main__":
    main()
