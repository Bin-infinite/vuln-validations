#!/usr/bin/env python3
from pathlib import Path


INPUT_DIR = Path(__file__).resolve().parents[1] / "inputs"
OUT = INPUT_DIR / "tiny.m2v"
FRAME_OUT = INPUT_DIR / "frame.m2v"

# Minimal MPEG-1/2 video elementary stream fragment:
# sequence_header_code followed by 32 bytes of 0xff. This is intentionally
# malformed but enough for rfmpgvid to enter MPEG video header parsing.
OUT.write_bytes(bytes([0x00, 0x00, 0x01, 0xB3]) + bytes([0xFF]) * 32)
print(OUT)


class Bits:
    def __init__(self):
        self.bits = []

    def put(self, value, width):
        for bit in range(width - 1, -1, -1):
            self.bits.append((value >> bit) & 1)

    def bytes(self):
        while len(self.bits) % 8:
            self.bits.append(0)
        out = bytearray()
        for i in range(0, len(self.bits), 8):
            value = 0
            for bit in self.bits[i:i + 8]:
                value = (value << 1) | bit
            out.append(value)
        return bytes(out)


seq = Bits()
seq.put(16, 12)       # horizontal_size_value
seq.put(16, 12)       # vertical_size_value
seq.put(1, 4)         # aspect_ratio_information
seq.put(3, 4)         # frame_rate_code: 25 fps
seq.put(0x3FFFF, 18)  # bit_rate_value
seq.put(1, 1)         # marker_bit
seq.put(112, 10)      # vbv_buffer_size_value
seq.put(0, 1)         # constrained_parameters_flag
seq.put(0, 1)         # load_intra_quantiser_matrix
seq.put(0, 1)         # load_non_intra_quantiser_matrix

pic = Bits()
pic.put(0, 10)        # temporal_reference
pic.put(1, 3)         # picture_coding_type: I picture
pic.put(0xFFFF, 16)   # vbv_delay
pic.put(0, 1)         # no extra_bit_picture

FRAME_OUT.write_bytes(
    b"\x00\x00\x01\xb3" + seq.bytes()
    + b"\x00\x00\x01\x00" + pic.bytes() + b"\x00\x00\x01\x00" + pic.bytes()
)
print(FRAME_OUT)
