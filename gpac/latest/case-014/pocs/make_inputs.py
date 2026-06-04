#!/usr/bin/env python3
"""Generate minimal AMR-family inputs for case-014 executable runs."""

from pathlib import Path


OUT = Path(__file__).resolve().parents[1] / "inputs"


def write(name: str, data: bytes) -> None:
    path = OUT / name
    path.write_bytes(data)
    print(path)


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    write("header_only.amr", b"#!AMR\n")
    write("one_incomplete_frame.amr", b"#!AMR\n\x04")
    write("one_silence_frame.amr", b"#!AMR\n\x44" + b"\x00" * 5)
    write("header_only.awb", b"#!AMR-WB\n")


if __name__ == "__main__":
    main()
