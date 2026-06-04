#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "libavcodec/avcodec.h"

extern const AVCodecParser ff_adx_parser;

const AVCodecParser *av_parser_iterate(void **opaque)
{
    (void)opaque;
    return NULL;
}

int main(void)
{
    AVCodecParserContext *parser = calloc(1, sizeof(*parser));
    AVCodecContext *avctx = calloc(1, sizeof(*avctx));
    uint8_t input[1 + AV_INPUT_BUFFER_PADDING_SIZE] = {0};
    const uint8_t *out = NULL;
    int out_size = 0;
    int consumed;

    if (!parser || !avctx) {
        fprintf(stderr, "failed to allocate parser or codec context\n");
        free(parser);
        free(avctx);
        return 2;
    }

    parser->parser = &ff_adx_parser;
    parser->priv_data = calloc(1, ff_adx_parser.priv_data_size);
    if (!parser->priv_data) {
        fprintf(stderr, "failed to allocate parser private context\n");
        free(parser);
        free(avctx);
        return 2;
    }

    avctx->codec_id = AV_CODEC_ID_ADPCM_ADX;
    avctx->codec_type = AVMEDIA_TYPE_AUDIO;
    avctx->ch_layout.nb_channels = INT_MAX / 18 + 1;

    consumed = ff_adx_parser.parser_parse(parser, avctx, &out, &out_size,
                                          input, 1);
    printf("consumed=%d out_size=%d channels=%d\n",
           consumed, out_size, avctx->ch_layout.nb_channels);

    if (ff_adx_parser.parser_close)
        ff_adx_parser.parser_close(parser);
    free(parser->priv_data);
    free(parser);
    free(avctx);
    return 0;
}
