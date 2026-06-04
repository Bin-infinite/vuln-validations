#!/usr/bin/env python3
from pathlib import Path

OUT = Path(__file__).resolve().parents[1] / "inputs" / "many_jpxdecode.pdf"
CHUNK = 4087
COUNT = 33


def main() -> None:
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with OUT.open("wb") as f:
        f.write(b"%PDF-1.4\n")
        for i in range(COUNT):
            marker = (
                f"obj{i}<</Subtype/Image/Filter/JPXDecode]/Length  1/"
                "Width 1/BitsPerComponent 8/Height 1>>stream\nA\nendstream\n"
            ).encode("ascii")
            f.write(marker)
            if len(marker) < CHUNK:
                f.write(b" " * (CHUNK - len(marker)))
        f.write(b"%%EOF\n")
    print(OUT)


if __name__ == "__main__":
    main()
