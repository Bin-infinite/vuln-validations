#include <stdio.h>
#include <stdint.h>

#include "libavcodec/packet.h"
#include "libavformat/avio.h"
#include "libavformat/iamf.h"
#include "libavformat/iamf_writer.h"
#include "libavutil/iamf.h"
#include "libavutil/mem.h"

int main(void)
{
    IAMFContext iamf = { 0 };
    IAMFAudioElement *element = NULL;
    IAMFParamDefinition *internal_def = NULL;
    AVIAMFParamDefinition *definition_param = NULL;
    AVIAMFParamDefinition *packet_param = NULL;
    size_t packet_param_size = 0;
    AVPacket *pkt = NULL;
    AVIOContext *out = NULL;
    uint8_t *out_buf = NULL;
    int ret = 1;

    definition_param = av_iamf_param_definition_alloc(AV_IAMF_PARAMETER_DEFINITION_RECON_GAIN, 1, NULL);
    packet_param = av_iamf_param_definition_alloc(AV_IAMF_PARAMETER_DEFINITION_RECON_GAIN, 1, &packet_param_size);
    element = av_mallocz(sizeof(*element));
    internal_def = av_mallocz(sizeof(*internal_def));
    iamf.param_definitions = av_mallocz(sizeof(*iamf.param_definitions));
    pkt = av_packet_alloc();

    if (!definition_param || !packet_param || !element || !internal_def ||
        !iamf.param_definitions || !pkt)
        goto cleanup;

    definition_param->parameter_id = 101;
    packet_param->parameter_id = 101;
    packet_param->duration = 1;
    packet_param->constant_subblock_duration = 1;

    /*
     * write_parameter_block() checks element->celement for recon-gain packet
     * side data after avio_open_dyn_buf().  A null celement takes the error
     * return that fails to close the opened dynamic buffer.
     */
    element->celement = NULL;
    internal_def->audio_element = element;
    internal_def->param = definition_param;
    internal_def->mode = 0;
    iamf.param_definitions[0] = internal_def;
    iamf.nb_param_definitions = 1;

    ret = avio_open_dyn_buf(&out);
    if (ret < 0)
        goto cleanup;

    ret = av_packet_add_side_data(pkt, AV_PKT_DATA_IAMF_RECON_GAIN_INFO_PARAM,
                                  (uint8_t *)packet_param,
                                  packet_param_size);
    if (ret < 0)
        goto cleanup;
    packet_param = NULL;

    ret = ff_iamf_write_parameter_blocks(&iamf, out, pkt, NULL);
    if (ret >= 0) {
        fprintf(stderr, "expected ff_iamf_write_parameter_blocks() to reject the crafted packet\n");
        ret = 2;
    } else {
        fprintf(stderr, "ff_iamf_write_parameter_blocks returned %d as expected\n", ret);
        ret = 0;
    }

cleanup:
    if (out) {
        int out_size = avio_close_dyn_buf(out, &out_buf);
        (void)out_size;
        av_free(out_buf);
    }
    av_packet_free(&pkt);
    av_free(packet_param);
    av_free(definition_param);
    av_free(internal_def);
    av_free(iamf.param_definitions);
    av_free(element);
    return ret;
}
