#include <stdio.h>
#include <stdlib.h>

#include <gpac/bitstream.h>
#include <gpac/maths.h>
#include <gpac/constants.h>

typedef struct __tag_bifs_enc GF_BifsEncoder;

GF_Err Q_EncCoordOnUnitSphere(GF_BifsEncoder *codec, GF_BitStream *bs,
                              u32 NbBits, u32 NbComp, Fixed *m_ft);

int main(int argc, char **argv)
{
    u32 nbits = 33;
    if (argc > 1) {
        nbits = (u32) strtoul(argv[1], NULL, 0);
    }

    Fixed coords[4] = {
        INT2FIX(1),
        INT2FIX(0),
        INT2FIX(0),
        INT2FIX(0)
    };
    GF_BitStream *bs = gf_bs_new(NULL, 0, GF_BITSTREAM_WRITE);
    if (!bs) {
        return 2;
    }

    GF_Err err = Q_EncCoordOnUnitSphere(NULL, bs, nbits, 3, coords);
    gf_bs_del(bs);

    fprintf(stderr, "Q_EncCoordOnUnitSphere returned %d for NbBits=%u\n", err, nbits);
    return err ? 1 : 0;
}
