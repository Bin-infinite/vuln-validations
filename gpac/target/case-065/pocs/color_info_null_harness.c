#include <gpac/internal/media_dev.h>
#include <gpac/isomedia.h>
#include <gpac/list.h>
#include <gpac/mpeg4_odf.h>
#include <gpac/tools.h>

#include <stdio.h>
#include <string.h>

static GF_NALUFFParam *make_sps(void)
{
    static const u8 sps[] = {
        0x67, 0x42, 0x00, 0x1e, 0xf4, 0xf4,
        0xdc, 0x04, 0x04, 0x04, 0x10
    };
    GF_NALUFFParam *slot = (GF_NALUFFParam *) gf_malloc(sizeof(GF_NALUFFParam));
    if (!slot) return NULL;
    memset(slot, 0, sizeof(*slot));
    slot->size = sizeof(sps);
    slot->data = (u8 *) gf_malloc(sizeof(sps));
    if (!slot->data) {
        gf_free(slot);
        return NULL;
    }
    memcpy(slot->data, sps, sizeof(sps));
    return slot;
}

int main(int argc, char **argv)
{
    const char *mode = argc > 1 ? argv[1] : "ok";
    GF_Err e;
    GF_ISOFile *file;
    GF_AVCConfig *cfg;
    GF_NALUFFParam *sps;
    u32 track, desc_idx = 0;
    u32 colour_type = 0;
    u16 colour_primaries = 0;
    u16 transfer_characteristics = 0;
    u16 matrix_coefficients = 0;
    Bool full_range_flag = GF_FALSE;

    gf_sys_init(GF_MemTrackerNone, NULL);

    file = gf_isom_open("/tmp/case-065-color-info.mp4", GF_ISOM_OPEN_WRITE, NULL);
    if (!file) {
        fprintf(stderr, "gf_isom_open failed\n");
        return 2;
    }
    track = gf_isom_new_track(file, 1, GF_ISOM_MEDIA_VISUAL, 1000);
    if (!track) {
        fprintf(stderr, "gf_isom_new_track failed\n");
        gf_isom_close(file);
        return 3;
    }
    cfg = gf_odf_avc_cfg_new();
    sps = make_sps();
    if (!cfg || !sps) {
        fprintf(stderr, "allocation failed\n");
        if (cfg) gf_odf_avc_cfg_del(cfg);
        if (sps) {
            gf_free(sps->data);
            gf_free(sps);
        }
        gf_isom_close(file);
        return 4;
    }
    cfg->configurationVersion = 1;
    cfg->AVCProfileIndication = 66;
    cfg->profile_compatibility = 0;
    cfg->AVCLevelIndication = 30;
    cfg->nal_unit_size = 4;
    gf_list_add(cfg->sequenceParameterSets, sps);

    e = gf_isom_avc_config_new(file, track, cfg, NULL, NULL, &desc_idx);
    gf_odf_avc_cfg_del(cfg);
    if (e) {
        fprintf(stderr, "gf_isom_avc_config_new failed: %d\n", e);
        gf_isom_close(file);
        return 5;
    }

    if (!strcmp(mode, "null-colour-type")) {
        e = gf_media_get_color_info(file, track, desc_idx, NULL,
                                    &colour_primaries, &transfer_characteristics,
                                    &matrix_coefficients, &full_range_flag);
    } else {
        e = gf_media_get_color_info(file, track, desc_idx, &colour_type,
                                    &colour_primaries, &transfer_characteristics,
                                    &matrix_coefficients, &full_range_flag);
        fprintf(stderr, "ret=%d type=%u prim=%u transfer=%u matrix=%u full=%u\n",
                e, colour_type, colour_primaries, transfer_characteristics,
                matrix_coefficients, full_range_flag);
    }

    gf_isom_close(file);
    gf_sys_close();
    return e ? 10 : 0;
}
