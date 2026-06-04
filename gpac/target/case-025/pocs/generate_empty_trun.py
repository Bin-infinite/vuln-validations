#!/usr/bin/env python3
from pathlib import Path


ROOT = Path("/home/kery-qi/yf/gpac/row-validation-output/case-025")
SRC = ROOT / "inputs" / "seed-fragmented.mp4"
DST = ROOT / "inputs" / "empty-trun.mp4"


def main() -> None:
    data = bytearray(SRC.read_bytes())

    # The seed contains one trun box at byte 904. Its sample_count field is the
    # 32-bit value immediately after the full-box version/flags field.
    trun_offset = 904
    if data[trun_offset:trun_offset + 12] != bytes.fromhex("000000147472756e00000100"):
        raise SystemExit("unexpected seed layout: trun box signature not found")
    if data[trun_offset + 12:trun_offset + 16] != (1).to_bytes(4, "big"):
        raise SystemExit("unexpected seed layout: trun sample_count is not 1")

    data[trun_offset + 12:trun_offset + 16] = (0).to_bytes(4, "big")
    DST.write_bytes(data)
    print(DST)


if __name__ == "__main__":
    main()
