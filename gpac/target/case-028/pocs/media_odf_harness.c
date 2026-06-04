#include <gpac/constants.h>
#include <gpac/isomedia.h>
#include <gpac/list.h>
#include <gpac/mpeg4_odf.h>
#include <gpac/sync_layer.h>
#include <gpac/tools.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fail_if_err(const char *label, GF_Err e)
{
	if (e != GF_OK) {
		fprintf(stderr, "%s failed: %d\n", label, e);
		return 1;
	}
	return 0;
}

static GF_ISOSample *make_od_update_sample(const char *au_path)
{
	GF_ODCodec *codec = NULL;
	GF_ODUpdate *od_update = NULL;
	GF_ObjectDescriptor *od = NULL;
	GF_ISOSample *sample = NULL;
	FILE *f = NULL;

	codec = gf_odf_codec_new();
	od_update = (GF_ODUpdate *) gf_odf_com_new(GF_ODF_OD_UPDATE_TAG);
	od = (GF_ObjectDescriptor *) gf_odf_desc_new(GF_ODF_OD_TAG);
	sample = gf_isom_sample_new();
	if (!codec || !od_update || !od || !sample)
		goto err;

	od->objectDescriptorID = 10;
	if (gf_list_add(od_update->objectDescriptors, od) != GF_OK)
		goto err;
	od = NULL;

	if (gf_odf_codec_add_com(codec, (GF_ODCom *) od_update) != GF_OK)
		goto err;
	od_update = NULL;
	if (gf_odf_codec_encode(codec, 1) != GF_OK)
		goto err;
	if (gf_odf_codec_get_au(codec, &sample->data, &sample->dataLength) != GF_OK)
		goto err;

	sample->DTS = 0;
	sample->CTS_Offset = 0;
	sample->IsRAP = 1;

	if (au_path) {
		f = fopen(au_path, "wb");
		if (!f)
			goto err;
		if (fwrite(sample->data, 1, sample->dataLength, f) != sample->dataLength)
			goto err;
		fclose(f);
		f = NULL;
	}

	gf_odf_codec_del(codec);
	return sample;

err:
	if (f)
		fclose(f);
	if (od)
		gf_odf_desc_del((GF_Descriptor *) od);
	if (od_update)
		gf_odf_com_del((GF_ODCom **) &od_update);
	if (codec)
		gf_odf_codec_del(codec);
	if (sample)
		gf_isom_sample_del(&sample);
	return NULL;
}

int main(int argc, char **argv)
{
	const char *mp4_path = (argc > 1) ? argv[1] : "media_odf_poc.mp4";
	const char *au_path = (argc > 2) ? argv[2] : NULL;
	GF_ISOFile *movie = NULL;
	GF_ESD *esd = NULL;
	GF_ISOSample *sample = NULL;
	GF_Err e;
	u32 od_track;
	u32 desc_index = 0;
	int exit_code = 1;

	gf_sys_init(GF_MemTrackerNone, NULL);

	movie = gf_isom_open(mp4_path, GF_ISOM_OPEN_WRITE, NULL);
	if (!movie) {
		fprintf(stderr, "gf_isom_open failed\n");
		goto done;
	}
	if (fail_if_err("gf_isom_set_brand_info", gf_isom_set_brand_info(movie, GF_ISOM_BRAND_MP42, 0)))
		goto done;
	if (fail_if_err("gf_isom_set_timescale", gf_isom_set_timescale(movie, 1000)))
		goto done;

	od_track = gf_isom_new_track(movie, 2, GF_ISOM_MEDIA_OD, 1000);
	if (!od_track) {
		fprintf(stderr, "gf_isom_new_track failed: %d\n", gf_isom_last_error(movie));
		goto done;
	}
	if (fail_if_err("gf_isom_set_track_enabled", gf_isom_set_track_enabled(movie, od_track, GF_TRUE)))
		goto done;

	esd = gf_odf_desc_esd_new(SLPredef_MP4);
	if (!esd)
		goto done;
	esd->decoderConfig->objectTypeIndication = GF_CODECID_OD_V1;
	esd->decoderConfig->streamType = GF_STREAM_OD;
	esd->ESID = 2;
	if (fail_if_err("gf_isom_new_mpeg4_description", gf_isom_new_mpeg4_description(movie, od_track, esd, NULL, NULL, &desc_index)))
		goto done;
	gf_odf_desc_del((GF_Descriptor *) esd);
	esd = NULL;

	sample = make_od_update_sample(au_path);
	if (!sample) {
		fprintf(stderr, "make_od_update_sample failed\n");
		goto done;
	}

	setenv("GPAC_FAIL_MEDIA_ODF_ALLOC", "1", 1);
	e = gf_isom_add_sample(movie, od_track, desc_index, sample);
	fprintf(stderr, "gf_isom_add_sample returned %d\n", e);
	unsetenv("GPAC_FAIL_MEDIA_ODF_ALLOC");
	exit_code = (e == GF_OUT_OF_MEM) ? 0 : 2;

done:
	if (esd)
		gf_odf_desc_del((GF_Descriptor *) esd);
	if (sample)
		gf_isom_sample_del(&sample);
	if (movie) {
		GF_Err close_e = gf_isom_close(movie);
		fprintf(stderr, "gf_isom_close returned %d\n", close_e);
	}
	gf_sys_close();
	return exit_code;
}
