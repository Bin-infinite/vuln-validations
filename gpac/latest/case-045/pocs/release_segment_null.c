#include <gpac/isomedia.h>

int main(int argc, char **argv)
{
    GF_ISOFile *movie;
    GF_Err e;

    if (argc != 2) return 2;

    movie = gf_isom_open(argv[1], GF_ISOM_OPEN_READ, NULL);
    if (!movie) return 3;

    e = gf_isom_release_segment(movie, GF_TRUE);
    gf_isom_close(movie);
    return (e == GF_OK) ? 0 : 1;
}
