#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#include <gpac/filters.h>
#include <gpac/constants.h>
#include <gpac/bitstream.h>

typedef struct
{
	Bool exporter, syncp;
	GF_FilterPid *ipid;
	GF_FilterPid *opid;
	Bool is_mpha;
	GF_BitStream *bs_w;
	u8 *dsi;
	u32 dsi_size;
	u32 dsi_crc;
	Bool update_dsi;
	GF_Fraction fdsi;
	u64 last_cts;
	u32 timescale;
} GF_MHASMxCtx;

extern GF_Err mhasmx_process(GF_Filter *filter);

static GF_MHASMxCtx g_ctx;
static GF_FilterPacket *g_src_pck = (GF_FilterPacket *) 0x1111;
static GF_FilterPacket *g_dst_pck = (GF_FilterPacket *) 0x2222;
static u8 *g_input;
static const u32 g_input_size = 0xFFFFFFFEU;

void *gf_filter_get_udta(GF_Filter *filter)
{
	(void) filter;
	return &g_ctx;
}

GF_FilterPacket *gf_filter_pid_get_packet(GF_FilterPid *PID)
{
	(void) PID;
	return g_src_pck;
}

const u8 *gf_filter_pck_get_data(GF_FilterPacket *pck, u32 *size)
{
	(void) pck;
	*size = g_input_size;
	return g_input;
}

GF_FilterSAPType gf_filter_pck_get_sap(GF_FilterPacket *pck)
{
	(void) pck;
	return GF_FILTER_SAP_NONE;
}

GF_FilterPacket *gf_filter_pck_new_alloc(GF_FilterPid *PID, u32 data_size, u8 **data)
{
	(void) PID;
	*data = malloc(data_size ? data_size : 1);
	if (!*data) return NULL;
	memset(*data, 0, data_size ? data_size : 1);
	fprintf(stderr, "allocated output packet size=%u\n", data_size);
	return g_dst_pck;
}

GF_FilterPacket *gf_filter_pck_new_ref(GF_FilterPid *PID, u32 data_offset, u32 data_size, GF_FilterPacket *source_packet)
{
	(void) PID;
	(void) data_offset;
	(void) data_size;
	(void) source_packet;
	return g_dst_pck;
}

GF_Err gf_filter_pck_forward(GF_FilterPacket *reference, GF_FilterPid *PID)
{
	(void) reference;
	(void) PID;
	return GF_OK;
}

Bool gf_filter_pck_has_properties(GF_FilterPacket *pck)
{
	(void) pck;
	return GF_FALSE;
}

GF_Err gf_filter_pck_merge_properties(GF_FilterPacket *pck_src, GF_FilterPacket *pck_dst)
{
	(void) pck_src;
	(void) pck_dst;
	return GF_OK;
}

GF_Err gf_filter_pck_set_byte_offset(GF_FilterPacket *pck, u64 byte_offset)
{
	(void) pck;
	(void) byte_offset;
	return GF_OK;
}

GF_Err gf_filter_pck_set_framing(GF_FilterPacket *pck, Bool is_start, Bool is_end)
{
	(void) pck;
	(void) is_start;
	(void) is_end;
	return GF_OK;
}

GF_Err gf_filter_pck_send(GF_FilterPacket *pck)
{
	(void) pck;
	return GF_OK;
}

void gf_filter_pid_drop_packet(GF_FilterPid *PID)
{
	(void) PID;
}

Bool gf_filter_pid_is_eos(GF_FilterPid *PID)
{
	(void) PID;
	return GF_FALSE;
}

void gf_filter_pid_set_eos(GF_FilterPid *PID)
{
	(void) PID;
}

int main(void)
{
	u8 dsi[1] = { 0 };
	memset(&g_ctx, 0, sizeof(g_ctx));
	g_ctx.ipid = (GF_FilterPid *) 0x3333;
	g_ctx.opid = (GF_FilterPid *) 0x4444;
	g_ctx.is_mpha = GF_TRUE;
	g_ctx.dsi = dsi;
	g_ctx.dsi_size = sizeof(dsi);
	g_input = mmap(NULL, g_input_size, PROT_READ | PROT_WRITE,
		MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
	if (g_input == MAP_FAILED) return 3;
	g_input[0] = 0x80;
	g_ctx.bs_w = gf_bs_new((u8 *) &g_ctx, 1, GF_BITSTREAM_WRITE);
	if (!g_ctx.bs_w) return 2;
	return (int) mhasmx_process((GF_Filter *) 0x5555);
}
