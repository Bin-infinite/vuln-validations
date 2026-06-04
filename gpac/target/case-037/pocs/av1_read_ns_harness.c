#define _GNU_SOURCE

#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <gpac/bitstream.h>
#include <gpac/tools.h>

typedef GF_BitStream *(*gf_bs_new_fn)(const u8 *buffer, u64 size, u32 mode);
typedef void (*gf_bs_del_fn)(GF_BitStream *bs);
typedef u32 (*av1_read_ns_fn)(GF_BitStream *bs, u32 n, const char *fname);

static uintptr_t parse_u64_arg(const char *value, const char *name)
{
	char *end = NULL;
	unsigned long long parsed = strtoull(value, &end, 0);
	if (!value[0] || (end && *end)) {
		fprintf(stderr, "invalid %s: %s\n", name, value);
		exit(2);
	}
	return (uintptr_t) parsed;
}

int main(int argc, char **argv)
{
	const char *lib_path;
	uintptr_t av1_read_ns_offset;
	u32 n;
	void *handle;
	void *public_symbol;
	Dl_info info;
	gf_bs_new_fn p_gf_bs_new;
	gf_bs_del_fn p_gf_bs_del;
	av1_read_ns_fn p_av1_read_ns;
	u8 bits[8] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
	GF_BitStream *bs;
	volatile u32 result;

	if (argc < 3 || argc > 4) {
		fprintf(stderr, "usage: %s /path/to/libgpac.so av1_read_ns_offset [n]\n", argv[0]);
		return 2;
	}

	lib_path = argv[1];
	av1_read_ns_offset = parse_u64_arg(argv[2], "av1_read_ns_offset");
	n = (argc == 4) ? (u32) parse_u64_arg(argv[3], "n") : 2147483647U;

	handle = dlopen(lib_path, RTLD_NOW | RTLD_LOCAL);
	if (!handle) {
		fprintf(stderr, "dlopen failed: %s\n", dlerror());
		return 2;
	}

	public_symbol = dlsym(handle, "gf_av1_parse_obu");
	p_gf_bs_new = (gf_bs_new_fn) dlsym(handle, "gf_bs_new");
	p_gf_bs_del = (gf_bs_del_fn) dlsym(handle, "gf_bs_del");
	if (!public_symbol || !p_gf_bs_new || !p_gf_bs_del) {
		fprintf(stderr, "required dynamic symbol missing\n");
		return 2;
	}
	if (!dladdr(public_symbol, &info) || !info.dli_fbase) {
		fprintf(stderr, "dladdr failed for gf_av1_parse_obu\n");
		return 2;
	}

	p_av1_read_ns = (av1_read_ns_fn) ((uintptr_t) info.dli_fbase + av1_read_ns_offset);
	bs = p_gf_bs_new(bits, sizeof(bits), GF_BITSTREAM_READ);
	if (!bs) {
		fprintf(stderr, "gf_bs_new failed\n");
		return 2;
	}

	result = p_av1_read_ns(bs, n, "case037_ns");
	printf("av1_read_ns(%u) returned %u\n", n, (u32) result);
	p_gf_bs_del(bs);
	return 0;
}
