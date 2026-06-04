#include <stdio.h>

#include <gpac/bitstream.h>
#include <gpac/xml.h>

int main(void)
{
	GF_BitStream *bs = gf_bs_new(NULL, 0, GF_BITSTREAM_WRITE);
	if (!bs) {
		fputs("gf_bs_new failed\n", stderr);
		return 2;
	}

	/*
	 * case-059: exercise the exported parser entrypoint with a NULL
	 * bsroot while keeping the output bitstream valid.
	 */
	GF_Err e = gf_xml_parse_bit_sequence_bs(NULL, NULL, NULL, bs);
	gf_bs_del(bs);
	return e ? 1 : 0;
}
