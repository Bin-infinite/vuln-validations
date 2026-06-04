#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libavcodec/avcodec.h"
#include "libavcodec/parser.h"

typedef struct G723_1ParseContext {
    ParseContext pc;
} G723_1ParseContext;

extern const AVCodecParser ff_g723_1_parser;

int ff_combine_frame(ParseContext *pc, int next, const uint8_t **buf, int *buf_size)
{
    (void)pc;
    (void)next;
    (void)buf;
    (void)buf_size;
    return 0;
}

void ff_parse_close(AVCodecParserContext *s)
{
    (void)s;
}

static int read_first_byte(const char *path, uint8_t *byte)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "fopen(%s): %s\n", path, strerror(errno));
        return 1;
    }

    if (fread(byte, 1, 1, f) != 1) {
        fprintf(stderr, "input must contain at least one byte\n");
        fclose(f);
        return 1;
    }

    fclose(f);
    return 0;
}

int main(int argc, char **argv)
{
    G723_1ParseContext priv = { 0 };
    AVCodecParserContext parser = { 0 };
    AVCodecContext ctx = { 0 };
    const uint8_t *out = NULL;
    int out_size = 0;
    uint8_t buf[1];

    if (argc != 2) {
        fprintf(stderr, "usage: %s one-byte-g723-input\n", argv[0]);
        return 2;
    }

    if (read_first_byte(argv[1], buf))
        return 1;

    parser.priv_data = &priv;
    ctx.codec_id = AV_CODEC_ID_G723_1;
    ctx.ch_layout.nb_channels = INT_MAX / 24 + 64;

    return ff_g723_1_parser.parser_parse(&parser, &ctx, &out, &out_size,
                                         buf, sizeof(buf)) == 0;
}
