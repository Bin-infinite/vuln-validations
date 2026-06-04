#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <gpac/constants.h>
#include <gpac/isomedia.h>
#include <gpac/list.h>
#include <gpac/mpeg4_odf.h>
#include <gpac/sync_layer.h>
#include <gpac/tools.h>

static int fail(const char *what, GF_Err e)
{
    fprintf(stderr, "%s failed: %s (%d)\n", what, gf_error_to_string(e), e);
    return 1;
}

static int make_input(const char *path)
{
    GF_Err e;
    GF_ISOFile *file;
    GF_ESD *od_esd;
    GF_ODCodec *codec;
    GF_ESDUpdate *update;
    GF_ES_ID_Ref *ref;
    GF_ISOSample *sample;
    u32 od_track, empty_track, desc_idx;

    unlink(path);

    e = gf_sys_init(GF_MemTrackerNone, NULL);
    if (e) return fail("gf_sys_init", e);

    file = gf_isom_open(path, GF_ISOM_OPEN_WRITE, NULL);
    if (!file) return fail("gf_isom_open(write)", GF_IO_ERR);
    gf_isom_set_storage_mode(file, GF_ISOM_STORE_FLAT);

    empty_track = gf_isom_new_track(file, 2, GF_ISOM_MEDIA_VISUAL, 1000);
    if (!empty_track) return fail("gf_isom_new_track(empty)", gf_isom_last_error(file));
    gf_isom_set_track_enabled(file, empty_track, GF_TRUE);

    od_track = gf_isom_new_track(file, 1, GF_ISOM_MEDIA_OD, 1000);
    if (!od_track) return fail("gf_isom_new_track(od)", gf_isom_last_error(file));
    gf_isom_set_track_enabled(file, od_track, GF_TRUE);

    od_esd = gf_odf_desc_esd_new(SLPredef_MP4);
    if (!od_esd) return fail("gf_odf_desc_esd_new", GF_OUT_OF_MEM);
    od_esd->ESID = 1;
    od_esd->decoderConfig->objectTypeIndication = GF_CODECID_OD_V1;
    od_esd->decoderConfig->streamType = GF_STREAM_OD;
    od_esd->decoderConfig->bufferSizeDB = 32;
    e = gf_isom_new_mpeg4_description(file, od_track, od_esd, NULL, NULL, &desc_idx);
    gf_odf_desc_del((GF_Descriptor *) od_esd);
    if (e) return fail("gf_isom_new_mpeg4_description(od)", e);

    codec = gf_odf_codec_new();
    update = (GF_ESDUpdate *) gf_odf_com_new(GF_ODF_ESD_UPDATE_TAG);
    ref = (GF_ES_ID_Ref *) gf_odf_desc_new(GF_ODF_ESD_REF_TAG);
    if (!codec || !update || !ref) return fail("odf allocation", GF_OUT_OF_MEM);

    update->ODID = 1;
    ref->trackRef = 2;
    e = gf_list_add(update->ESDescriptors, ref);
    if (e) return fail("gf_list_add", e);
    e = gf_odf_codec_add_com(codec, (GF_ODCom *) update);
    if (e) return fail("gf_odf_codec_add_com", e);
    e = gf_odf_codec_encode(codec, 1);
    if (e) return fail("gf_odf_codec_encode", e);

    sample = gf_isom_sample_new();
    if (!sample) return fail("gf_isom_sample_new", GF_OUT_OF_MEM);
    sample->DTS = 0;
    sample->CTS_Offset = 0;
    sample->IsRAP = RAP;
    e = gf_odf_codec_get_au(codec, &sample->data, &sample->dataLength);
    gf_odf_codec_del(codec);
    if (e) return fail("gf_odf_codec_get_au", e);

    e = gf_isom_add_sample(file, od_track, desc_idx, sample);
    gf_isom_sample_del(&sample);
    if (e) return fail("gf_isom_add_sample", e);

    e = gf_isom_close(file);
    gf_sys_close();
    if (e) return fail("gf_isom_close(write)", e);
    return 0;
}

static int read_input(const char *path)
{
    GF_Err e;
    GF_ISOFile *file;
    GF_ISOSample *sample;
    u32 od_track, desc_idx = 0;

    e = gf_sys_init(GF_MemTrackerNone, NULL);
    if (e) return fail("gf_sys_init", e);

    file = gf_isom_open(path, GF_ISOM_OPEN_READ, NULL);
    if (!file) return fail("gf_isom_open(read)", GF_IO_ERR);

    od_track = gf_isom_get_track_by_id(file, 1);
    fprintf(stderr, "od_track=%u sample_count=%u\n", od_track, od_track ? gf_isom_get_sample_count(file, od_track) : 0);
    sample = gf_isom_get_sample(file, od_track, 1, &desc_idx);
    if (sample) {
        fprintf(stderr, "unexpected successful sample: desc=%u size=%u\n", desc_idx, sample->dataLength);
        gf_isom_sample_del(&sample);
    } else {
        fprintf(stderr, "gf_isom_get_sample failed as expected: %s\n", gf_error_to_string(gf_isom_last_error(file)));
    }

    e = gf_isom_close(file);
    gf_sys_close();
    if (e) return fail("gf_isom_close(read)", e);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s make|read path\n", argv[0]);
        return 2;
    }
    if (!strcmp(argv[1], "make")) return make_input(argv[2]);
    if (!strcmp(argv[1], "read")) return read_input(argv[2]);
    fprintf(stderr, "unknown mode: %s\n", argv[1]);
    return 2;
}
