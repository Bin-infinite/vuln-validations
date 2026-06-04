#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <gpac/bitstream.h>
#include <gpac/laser.h>
#include <gpac/scenegraph.h>
#include <gpac/tools.h>

static u32 bit_size_u32(u32 val)
{
	u32 bits = 0;
	do {
		bits++;
		val >>= 1;
	} while (val);
	return bits;
}

static void write_vlu5(GF_BitStream *bs, u32 val)
{
	u32 nb_bits = bit_size_u32(val);
	u32 nb_words = (nb_bits + 3) / 4;
	u32 payload_bits = nb_words * 4;

	while (nb_words) {
		nb_words--;
		gf_bs_write_int(bs, nb_words ? 1 : 0, 1);
	}
	gf_bs_write_int(bs, val, payload_bits);
}

static void write_vlu8(GF_BitStream *bs, u32 val)
{
	u32 nb_bits = bit_size_u32(val);
	u32 nb_words = (nb_bits + 6) / 7;
	u32 payload_bits = nb_words * 7;

	while (nb_words) {
		nb_words--;
		gf_bs_write_int(bs, nb_words ? 1 : 0, 1);
	}
	gf_bs_write_int(bs, val, payload_bits);
}

static void write_aligned_string(GF_BitStream *bs, const char *str)
{
	u32 len = str ? (u32) strlen(str) : 0;
	gf_bs_align(bs);
	write_vlu8(bs, len);
	if (len) gf_bs_write_data(bs, (const u8 *) str, len);
}

static void finish_bs(GF_BitStream *bs, u8 **out, u32 *out_len)
{
	gf_bs_get_content(bs, out, out_len);
	gf_bs_del(bs);
}

static void write_laser_header(GF_BitStream *bs, Bool reset_context)
{
	gf_bs_write_int(bs, reset_context ? 1 : 0, 1); /* resetEncodingContext */
	gf_bs_write_int(bs, 0, 1);                    /* opt_group */
	gf_bs_write_int(bs, 0, 1);                    /* colorInitialisation */
	gf_bs_write_int(bs, 0, 1);                    /* fontInitialisation */
	gf_bs_write_int(bs, 0, 1);                    /* privateDataIdentifierInitialisation */
	gf_bs_write_int(bs, 0, 1);                    /* anyXMLInitialisation */
	write_vlu5(bs, 0);                            /* countG */
	gf_bs_write_int(bs, 0, 1);                    /* hasExtension */
}

static void write_id(GF_BitStream *bs, u32 id)
{
	gf_bs_write_int(bs, 1, 1);     /* has_id */
	write_vlu5(bs, id - 1);        /* ID */
	gf_bs_write_int(bs, 0, 1);     /* reserved */
}

static void write_no_id(GF_BitStream *bs)
{
	gf_bs_write_int(bs, 0, 1);
}

static void write_any_attribute_absent(GF_BitStream *bs)
{
	gf_bs_write_int(bs, 0, 1);     /* has_attrs */
}

static void write_object_content_absent(GF_BitStream *bs)
{
	gf_bs_write_int(bs, 0, 1);     /* has_private_attr */
}

static void write_svg_common_after_id(GF_BitStream *bs)
{
	gf_bs_write_int(bs, 0, 1);     /* has_rare */
	gf_bs_write_int(bs, 0, 1);     /* fill */
	gf_bs_write_int(bs, 0, 1);     /* has_stroke */
	gf_bs_write_int(bs, 0, 1);     /* baseProfile */
	gf_bs_write_int(bs, 0, 1);     /* contentScriptType */
	gf_bs_write_int(bs, 0, 1);     /* externalResourcesRequired */
	gf_bs_write_int(bs, 0, 32);    /* height */
	gf_bs_write_int(bs, 0, 3);     /* height units */
	gf_bs_write_int(bs, 0, 1);     /* hasPlaybackOrder */
	gf_bs_write_int(bs, 0, 1);     /* hasPreserveAspectRatio */
	gf_bs_write_int(bs, 0, 1);     /* has_snapshotTime */
	gf_bs_write_int(bs, 0, 1);     /* hasSyncBehavior */
	gf_bs_write_int(bs, 0, 1);     /* hasSyncToleranceDefault */
	gf_bs_write_int(bs, 0, 1);     /* hasTimelineBegin */
	gf_bs_write_int(bs, 0, 1);     /* version */
	gf_bs_write_int(bs, 0, 1);     /* hasViewBox */
	gf_bs_write_int(bs, 0, 32);    /* width */
	gf_bs_write_int(bs, 0, 3);     /* width units */
	gf_bs_write_int(bs, 0, 1);     /* hasZoomAndPan */
	write_any_attribute_absent(bs);
}

static void write_use_with_unresolved_href(GF_BitStream *bs)
{
	gf_bs_write_int(bs, 44, 6);    /* LSR_SCENE_CONTENT_MODEL_use */
	write_id(bs, 1);
	gf_bs_write_int(bs, 0, 1);     /* has_rare */
	gf_bs_write_int(bs, 0, 1);     /* fill */
	gf_bs_write_int(bs, 0, 1);     /* has_stroke */
	gf_bs_write_int(bs, 0, 1);     /* externalResourcesRequired */
	gf_bs_write_int(bs, 0, 1);     /* hasOverflow */
	gf_bs_write_int(bs, 0, 1);     /* x */
	gf_bs_write_int(bs, 0, 1);     /* y */
	gf_bs_write_int(bs, 1, 1);     /* has_href */
	gf_bs_write_int(bs, 0, 1);     /* hasUri */
	gf_bs_write_int(bs, 1, 1);     /* hasID */
	write_vlu5(bs, 1);             /* idref: node id 2, stored as unresolved "N1" */
	gf_bs_write_int(bs, 0, 1);     /* idref reserved */
	gf_bs_write_int(bs, 0, 1);     /* hasStreamID */
	write_any_attribute_absent(bs);
	write_object_content_absent(bs);
	gf_bs_write_int(bs, 0, 1);     /* child opt_group */
}

static void build_dsi(u8 **out, u32 *out_len)
{
	GF_BitStream *bs = gf_bs_new(NULL, 0, GF_BITSTREAM_WRITE);

	gf_bs_write_int(bs, 1, 8);     /* profile */
	gf_bs_write_int(bs, 1, 8);     /* level */
	gf_bs_write_int(bs, 0, 3);     /* reserved */
	gf_bs_write_int(bs, 0, 2);     /* pointsCodec */
	gf_bs_write_int(bs, 0, 4);     /* pathComponents */
	gf_bs_write_int(bs, 0, 1);     /* fullRequestHost */
	gf_bs_write_int(bs, 0, 1);     /* default time_resolution */
	gf_bs_write_int(bs, 7, 4);     /* colorComponentBits - 1 */
	gf_bs_write_int(bs, 0, 4);     /* resolution */
	gf_bs_write_int(bs, 12, 5);    /* coord_bits */
	gf_bs_write_int(bs, 0, 4);     /* scale_bits_minus_coord_bits */
	gf_bs_write_int(bs, 1, 1);     /* newSceneIndicator */
	gf_bs_write_int(bs, 0, 3);     /* reserved */
	gf_bs_write_int(bs, 4, 4);     /* extensionIDBits */
	finish_bs(bs, out, out_len);
}

static void build_au1(u8 **out, u32 *out_len)
{
	GF_BitStream *bs = gf_bs_new(NULL, 0, GF_BITSTREAM_WRITE);

	write_laser_header(bs, GF_TRUE);
	write_vlu5(bs, 0);             /* one implicit command */
	gf_bs_write_int(bs, 4, 4);     /* LSR_UPDATE_NEW_SCENE */
	write_any_attribute_absent(bs);

	write_id(bs, 3);               /* root svg id */
	write_svg_common_after_id(bs);
	write_object_content_absent(bs);
	gf_bs_write_int(bs, 1, 1);     /* root has children */
	write_vlu5(bs, 1);             /* one child */
	write_use_with_unresolved_href(bs);
	gf_bs_write_int(bs, 0, 1);     /* final opt_group */

	finish_bs(bs, out, out_len);
}

static void write_replace_use_href_with_short_string(GF_BitStream *bs)
{
	gf_bs_write_int(bs, 6, 4);     /* LSR_UPDATE_REPLACE */
	gf_bs_write_int(bs, 1, 1);     /* has_attributeName */
	gf_bs_write_int(bs, 0, 1);     /* direct attribute code */
	gf_bs_write_int(bs, 122, 8);   /* TAG_XLINK_ATT_href in LASeR table */
	gf_bs_write_int(bs, 0, 1);     /* has_index */
	gf_bs_write_int(bs, 0, 1);     /* has_operandAttribute */
	gf_bs_write_int(bs, 0, 1);     /* has_operandElementId */
	write_vlu5(bs, 0);             /* ref: node id 1 */
	gf_bs_write_int(bs, 0, 1);     /* ref reserved */
	gf_bs_write_int(bs, 1, 1);     /* has_value */
	gf_bs_write_int(bs, 1, 1);     /* XMLRI hasUri */
	write_aligned_string(bs, "#"); /* too short for lsr_read_id's "#N..." assumption */
	gf_bs_write_int(bs, 0, 1);     /* hasData */
	gf_bs_write_int(bs, 0, 1);     /* hasID */
	gf_bs_write_int(bs, 0, 1);     /* hasStreamID */
	write_any_attribute_absent(bs);
	gf_bs_write_int(bs, 0, 1);     /* opt_group */
}

static void write_insert_rect_id2_under_root(GF_BitStream *bs)
{
	gf_bs_write_int(bs, 3, 4);     /* LSR_UPDATE_INSERT */
	gf_bs_write_int(bs, 1, 1);     /* has_attributeName */
	gf_bs_write_int(bs, 0, 1);     /* direct attribute code */
	gf_bs_write_int(bs, 7, 8);     /* TAG_LSR_ATT_children in LASeR table */
	gf_bs_write_int(bs, 0, 1);     /* has_index */
	write_vlu5(bs, 2);             /* ref: root node id 3 */
	gf_bs_write_int(bs, 0, 1);     /* ref reserved */
	gf_bs_write_int(bs, 0, 1);     /* has_value */
	write_any_attribute_absent(bs);
	gf_bs_write_int(bs, 1, 1);     /* opt_group: one inserted child */
	gf_bs_write_int(bs, 0, 1);     /* update content model primary table */
	gf_bs_write_int(bs, 21, 6);    /* LSR_UPDATE_CONTENT_MODEL_rect */
	write_id(bs, 2);               /* triggers deferred_hrefs resolution */

	/* Padding for the non-crashing path, not expected to be reached with ASan. */
	gf_bs_write_int(bs, 0, 1);     /* rect has_rare */
	gf_bs_write_int(bs, 0, 1);     /* rect fill */
	gf_bs_write_int(bs, 0, 1);     /* rect stroke */
	gf_bs_write_int(bs, 0, 12);    /* height */
	gf_bs_write_int(bs, 0, 1);     /* rx */
	gf_bs_write_int(bs, 0, 1);     /* ry */
	gf_bs_write_int(bs, 0, 12);    /* width */
	gf_bs_write_int(bs, 0, 1);     /* x */
	gf_bs_write_int(bs, 0, 1);     /* y */
	write_any_attribute_absent(bs);
	write_object_content_absent(bs);
	gf_bs_write_int(bs, 0, 1);     /* child opt_group */
}

static void build_au2(u8 **out, u32 *out_len)
{
	GF_BitStream *bs = gf_bs_new(NULL, 0, GF_BITSTREAM_WRITE);

	write_laser_header(bs, GF_FALSE);
	write_vlu5(bs, 1);             /* two commands total in first-implicit mode */
	write_replace_use_href_with_short_string(bs);
	write_insert_rect_id2_under_root(bs);
	gf_bs_write_int(bs, 0, 1);     /* final opt_group */

	finish_bs(bs, out, out_len);
}

static int write_file(const char *dir, const char *name, const u8 *data, u32 len)
{
	char path[2048];
	FILE *f;

	snprintf(path, sizeof(path), "%s/%s", dir, name);
	f = fopen(path, "wb");
	if (!f) {
		fprintf(stderr, "failed to open %s: %s\n", path, strerror(errno));
		return 1;
	}
	if (len && fwrite(data, 1, len, f) != len) {
		fprintf(stderr, "failed to write %s\n", path);
		fclose(f);
		return 1;
	}
	fclose(f);
	return 0;
}

int main(int argc, char **argv)
{
	const char *input_dir = (argc > 1) ? argv[1] : ".";
	GF_SceneGraph *sg;
	GF_LASeRCodec *dec;
	u8 *dsi = NULL, *au1 = NULL, *au2 = NULL;
	u32 dsi_len = 0, au1_len = 0, au2_len = 0;
	GF_Err e;

	e = gf_sys_init(GF_MemTrackerNone, "0");
	if (e) {
		fprintf(stderr, "gf_sys_init failed: %d\n", e);
		return 2;
	}

	build_dsi(&dsi, &dsi_len);
	build_au1(&au1, &au1_len);
	build_au2(&au2, &au2_len);

	if (write_file(input_dir, "case-001-dsi.bin", dsi, dsi_len) ||
	    write_file(input_dir, "case-001-au1.lsr", au1, au1_len) ||
	    write_file(input_dir, "case-001-au2.lsr", au2, au2_len)) {
		return 2;
	}

	sg = gf_sg_new();
	dec = gf_laser_decoder_new(sg);
	e = gf_laser_decoder_configure_stream(dec, 1, dsi, dsi_len);
	fprintf(stderr, "configure_stream=%d dsi_len=%u au1_len=%u au2_len=%u\n", e, dsi_len, au1_len, au2_len);
	if (e) return 3;

	e = gf_laser_decode_au(dec, 1, au1, au1_len);
	fprintf(stderr, "decode_au1=%d\n", e);
	if (e) return 4;

	e = gf_laser_decode_au(dec, 1, au2, au2_len);
	fprintf(stderr, "decode_au2=%d\n", e);

	gf_laser_decoder_del(dec);
	gf_sg_del(sg);
	gf_free(dsi);
	gf_free(au1);
	gf_free(au2);
	gf_sys_close();
	return e ? 5 : 0;
}
