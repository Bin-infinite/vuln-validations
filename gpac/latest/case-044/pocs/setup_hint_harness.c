#include <gpac/isomedia.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    GF_ISOFile *file;
    u32 i;
    u32 count;

    if (argc != 2) {
        fprintf(stderr, "usage: %s INPUT.mp4\n", argv[0]);
        return 2;
    }

    file = gf_isom_open(argv[1], GF_ISOM_OPEN_EDIT, NULL);
    if (!file) {
        fprintf(stderr, "open failed\n");
        return 3;
    }

    count = gf_isom_get_track_count(file);
    for (i = 1; i <= count; i++) {
        if (gf_isom_get_media_type(file, i) == GF_ISOM_MEDIA_HINT) {
            GF_Err e = gf_isom_setup_hint_track(file, i, GF_ISOM_HINT_RTP);
            fprintf(stderr, "gf_isom_setup_hint_track returned %d\n", e);
            gf_isom_close(file);
            return e ? 1 : 0;
        }
    }

    fprintf(stderr, "no hint track found\n");
    gf_isom_close(file);
    return 4;
}
