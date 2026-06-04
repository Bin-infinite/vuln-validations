#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>

typedef void *(*gf_malloc_fn)(size_t);

static gf_malloc_fn real_gf_malloc;

void *gf_malloc(size_t size)
{
	void *caller = __builtin_return_address(0);
	Dl_info info;

	if (!real_gf_malloc)
		real_gf_malloc = (gf_malloc_fn) dlsym(RTLD_NEXT, "gf_malloc");

	if (dladdr(caller, &info) && info.dli_fname && strstr(info.dli_fname, "libgpac")) {
		unsigned long caller_offset = (unsigned long) ((uintptr_t) caller - (uintptr_t) info.dli_fbase);
		if (size == 0x48 || size == 0x58 || size == 0x68) {
			char buf[256];
			int n = snprintf(buf, sizeof(buf), "[case-028-log] size=0x%zx caller_offset=0x%lx symbol=%s\n",
				size, caller_offset, info.dli_sname ? info.dli_sname : "(none)");
			if (n > 0) write(STDERR_FILENO, buf, (size_t) n);
		}
	}

	return real_gf_malloc ? real_gf_malloc(size) : malloc(size);
}
