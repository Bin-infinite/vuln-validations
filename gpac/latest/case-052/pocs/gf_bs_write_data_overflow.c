#include <stdint.h>
#include <stdio.h>

#include <gpac/bitstream.h>

int main(void)
{
    const u64 declared_size = (((u64) 1) << 32) + 1;
    const u8 payload[16] = {
        0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
        0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f, 0x50
    };
    GF_BitStream *bs = gf_bs_new(NULL, declared_size, GF_BITSTREAM_WRITE);
    if (!bs) {
        fprintf(stderr, "gf_bs_new returned NULL\n");
        return 2;
    }

    (void) gf_bs_write_data(bs, payload, sizeof(payload));
    gf_bs_del(bs);
    return 0;
}
