#include <stdio.h>
#include <string.h>

#include <gpac/internal/isomedia_dev.h>

int main(void)
{
    GF_SampleTableBox stbl;
    GF_SampleSizeBox stsz;
    GF_SampleToChunkBox stsc;
    GF_ChunkOffsetBox stco;
    GF_StscEntry stsc_entries[1];
    u32 offsets[1] = {0};

    memset(&stbl, 0, sizeof(stbl));
    memset(&stsz, 0, sizeof(stsz));
    memset(&stsc, 0, sizeof(stsc));
    memset(&stco, 0, sizeof(stco));
    memset(stsc_entries, 0, sizeof(stsc_entries));

    /*
     * stbl_RemoveChunk assumes the caller passes a sampleNumber compatible with
     * the already-updated sample table. Here sampleNumber 2 with one stsc entry
     * drives the stsc->nb_entries - sampleNumber subtraction below zero.
     */
    stsz.sampleCount = 1;

    stsc.nb_entries = 1;
    stsc.alloc_size = 1;
    stsc.entries = stsc_entries;
    stsc_entries[0].firstChunk = 1;
    stsc_entries[0].nextChunk = 0;
    stsc_entries[0].samplesPerChunk = 1;
    stsc_entries[0].sampleDescriptionIndex = 1;

    stco.type = GF_ISOM_BOX_TYPE_STCO;
    stco.nb_entries = 1;
    stco.alloc_size = 1;
    stco.offsets = offsets;

    stbl.SampleSize = &stsz;
    stbl.SampleToChunk = &stsc;
    stbl.ChunkOffset = (GF_Box *)&stco;

    GF_Err e = stbl_RemoveChunk(&stbl, 2, 1);
    printf("stbl_RemoveChunk returned %d\n", e);
    return e ? 1 : 0;
}
