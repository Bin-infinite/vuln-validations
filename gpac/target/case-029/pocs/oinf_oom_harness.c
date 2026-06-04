#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <gpac/avparse.h>
#include <gpac/constants.h>
#include <gpac/filters.h>
#include <gpac/internal/isomedia_dev.h>
#include <gpac/internal/media_dev.h>

#if __has_include(<sanitizer/lsan_interface.h>)
#include <sanitizer/lsan_interface.h>
#else
void __lsan_do_leak_check(void);
#endif

#define NALUDMX_SET_HEVC_OINF_OFFSET 0x1c70b28UL
#define LHEVC_PTL_GF_MALLOC_RET_OFFSET 0x1c710f1UL

GF_OPT_ENUM(GF_DolbyVisionSignalingMode,
    DVMODE_NONE = 0,
    DVMODE_AUTO,
    DVMODE_FORCE,
    DVMODE_CLEAN,
    DVMODE_SINGLE,
);

typedef struct
{
    u64 pos;
    Double duration;
    u32 roll_count;
} NALUIdx;

typedef struct
{
    u32 layer_id_plus_one;
    u32 min_temporal_id, max_temporal_id;
} LHVCLayerInfo;

GF_OPT_ENUM(GF_GOPBufferingMode,
    STRICT_POC_OFF = 0,
    STRICT_POC_ON,
    STRICT_POC_ERROR,
);

typedef struct
{
    GF_Fraction fps;
    Double index;
    Bool explicit, force_sync, nosei, importer, subsamples, nosvc, novpsext, deps, seirw, audelim, keepfiller, analyze, notime, refs;
    u32 nal_length;
    GF_GOPBufferingMode strict_poc;
    u32 bsdbg;
    GF_Fraction dur;
    GF_DolbyVisionSignalingMode dv_mode;
    u32 dv_profile, dv_compatid;
    GF_FilterPid *ipid;
    GF_FilterPid *opid;
    GF_BitStream *bs_r;
    GF_BitStream *bs_w;
    u64 cts, dts, prev_dts, prev_cts;
    u32 pck_duration;
    u32 width, height;
    u32 crc_cfg, crc_cfg_enh;
    GF_Fraction sar;
    GF_Fraction cur_fps;
    GF_Fraction64 duration;
    Double start_range;
    Bool in_seek;
    u32 seek_gdr_count;
    Bool first_gdr;
    Bool is_playing;
    Bool is_file, file_loaded;
    Bool initial_play_done;
    NALUIdx *indexes;
    u32 index_alloc_size, index_size;
    u32 timescale;
    Bool input_is_au_start;
    GF_FilterPacket *src_pck;
    Bool full_au_source;
    s32 max_total_delay;
    u32 max_nalu_size_allowed;
    u32 resume_from;
    Bool nal_adjusted;
    u32 codecid;
    const char *log_name;
    GF_List *pck_queue;
    u64 dts_last_IDR;
    u32 max_nalu_size;
    u8 *nal_store;
    u32 nal_store_size, nal_store_alloc;
    GF_List *sps, *pps, *vps, *sps_ext, *pps_svc, *vvc_aps_pre, *vvc_dci, *vvc_opi, *sei_prefix;
    u32 ps_modified;
    Bool ps_changed;
    u32 nb_idr, nb_i, nb_p, nb_b, nb_sp, nb_si, nb_sei, nb_nalus, nb_aud, nb_cra;
    Bool has_islice;
    GF_FilterSAPType au_sap;
    u32 nb_slices_in_au;
    Bool au_sap2_poc_reset;
    u32 field_type;
    s32 sei_recovery_frame_count;
    u32 use_opengop_gdr;
    s32 last_poc, max_last_poc, max_last_b_poc, poc_diff, prev_last_poc, min_poc, poc_shift;
    Bool poc_probe_done;
    Bool min_poc_probe_done;
    GF_FilterPacket *first_pck_in_au;
    Bool has_ref_slices;
    Bool has_redundant;
    Bool last_frame_is_idr;
    char *sei_buffer;
    u32 sei_buffer_size, sei_buffer_alloc;
    u32 subsamp_buffer_alloc, subsamp_buffer_size, subs_mapped_bytes;
    char *subsamp_buffer;
    AVCState *avc_state;
    char *svc_prefix_buffer;
    u32 svc_prefix_buffer_size, svc_prefix_buffer_alloc;
    u32 svc_nalu_prefix_reserved;
    u8 svc_nalu_prefix_priority;
    HEVCState *hevc_state;
    u32 nb_e_idr, nb_e_i, nb_e_p, nb_e_b;
    Bool vvc_no_stats;
    LHVCLayerInfo linf[64];
    u8 max_temporal_id[64];
    u8 min_layer_id;
    VVCState *vvc_state;
    Bool has_initial_aud;
    char init_aud[3];
    Bool interlaced;
    Bool is_mvc;
    u32 bitrate;
    u32 nb_frames;
    u8 last_layer_id, last_temporal_id;
    u32 clli_crc, mdcv_crc;
    u32 nb_dv_rpu, nb_dv_el;
    u32 valid_ps_flags;
    Bool check_prev_sap2;
    s32 prev_sap2_poc;
    Bool sap2_as_sap1;
    GF_FilterPacket *prev_sap;
    GF_SEILoader *sei_loader;
    Bool has_colr_info;
} GF_NALUDmxCtx;

static int fail_active;
static int fail_once;
static size_t fail_size;
static uintptr_t fail_return_addr;

void *gf_malloc(size_t size)
{
    static void *(*real_gf_malloc)(size_t);

    if (!real_gf_malloc) {
        real_gf_malloc = dlsym(RTLD_NEXT, "gf_malloc");
        if (!real_gf_malloc) {
            fprintf(stderr, "could not resolve real gf_malloc: %s\n", dlerror());
            abort();
        }
    }
    if (fail_active && fail_once && size == fail_size && (uintptr_t) __builtin_return_address(0) == fail_return_addr) {
        fail_once = 0;
        fprintf(stderr, "harness: forcing gf_malloc(%zu) to fail at return address 0x%lx\n", size, (unsigned long) fail_return_addr);
        return NULL;
    }
    return real_gf_malloc(size);
}

static uintptr_t libgpac_base;

static int find_libgpac(struct dl_phdr_info *info, size_t size, void *data)
{
    (void) size;
    (void) data;
    if (info->dlpi_name && strstr(info->dlpi_name, "libgpac.so")) {
        libgpac_base = (uintptr_t) info->dlpi_addr;
        return 1;
    }
    return 0;
}

int main(void)
{
    GF_Err (*target)(GF_NALUDmxCtx *, u8 *);
    GF_NALUDmxCtx *ctx;
    GF_NALUFFParam *vps_sl;
    HEVC_VPS *vps;
    GF_Err e;

    if (gf_sys_init(GF_MemTrackerNone, NULL)) {
        fprintf(stderr, "gf_sys_init failed\n");
        return 2;
    }

    dl_iterate_phdr(find_libgpac, NULL);
    if (!libgpac_base) {
        fprintf(stderr, "could not find libgpac base\n");
        return 2;
    }

    target = (GF_Err (*)(GF_NALUDmxCtx *, u8 *)) (libgpac_base + NALUDMX_SET_HEVC_OINF_OFFSET);
    ctx = calloc(1, sizeof(*ctx));
    vps_sl = calloc(1, sizeof(*vps_sl));
    if (!ctx || !vps_sl) {
        fprintf(stderr, "harness setup allocation failed\n");
        return 2;
    }

    ctx->vps = gf_list_new();
    ctx->hevc_state = calloc(1, sizeof(*ctx->hevc_state));
    if (!ctx->vps || !ctx->hevc_state) {
        fprintf(stderr, "harness GPAC setup allocation failed\n");
        return 2;
    }
    vps_sl->id = 0;
    gf_list_add(ctx->vps, vps_sl);

    vps = &ctx->hevc_state->vps[0];
    vps->vps_extension_found = GF_TRUE;
    vps->max_layers = 2;
    vps->num_profile_tier_level = 1;

    fail_size = sizeof(LHEVC_ProfileTierLevel);
    fail_return_addr = libgpac_base + LHEVC_PTL_GF_MALLOC_RET_OFFSET;
    fail_once = 1;
    fail_active = 1;
    e = target(ctx, NULL);
    fail_active = 0;

    fprintf(stderr, "harness: naludmx_set_hevc_oinf returned %d\n", e);

    gf_list_del(ctx->vps);
    free(vps_sl);
    free(ctx->hevc_state);
    free(ctx);
    gf_sys_close();

    __lsan_do_leak_check();
    return e == GF_OUT_OF_MEM ? 0 : 3;
}
