#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef void *(*gf_malloc_fn)(size_t);

static gf_malloc_fn real_gf_malloc;
static int failed_once;

static unsigned long parse_offset(const char *value, unsigned long fallback)
{
	char *end = NULL;
	unsigned long parsed;
	if (!value || !*value)
		return fallback;
	parsed = strtoul(value, &end, 0);
	return (end && *end) ? fallback : parsed;
}

void *gf_malloc(size_t size)
{
	void *caller = __builtin_return_address(0);
	Dl_info info;

	if (!real_gf_malloc)
		real_gf_malloc = (gf_malloc_fn) dlsym(RTLD_NEXT, "gf_malloc");
	if (!real_gf_malloc)
		return malloc(size);

	if (!failed_once && getenv("GPAC_FAIL_MEDIA_ODF_ALLOC") && (size == 0x48)
	    && dladdr(caller, &info) && info.dli_fname && strstr(info.dli_fname, "libgpac")) {
		unsigned long caller_offset = (unsigned long) ((uintptr_t) caller - (uintptr_t) info.dli_fbase);
		unsigned long target = parse_offset(getenv("GPAC_FAIL_CALLER_OFFSET"), 0x10f6fffUL);
		if (caller_offset == target) {
			static const char msg[] = "[case-028] forced gf_malloc failure in Media_ParseODFrame\n";
			failed_once = 1;
			write(STDERR_FILENO, msg, sizeof(msg) - 1);
			return NULL;
		}
	}

	return real_gf_malloc(size);
}
