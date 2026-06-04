#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void *(*real_gf_malloc)(size_t);
static __thread int resolving;
static unsigned long gf_malloc_count;

static void resolve_gf_malloc(void)
{
	if (real_gf_malloc || resolving)
		return;
	resolving = 1;
	real_gf_malloc = (void *(*)(size_t)) dlsym(RTLD_NEXT, "gf_malloc");
	resolving = 0;
}

void *gf_malloc(size_t size)
{
	void *caller;
	Dl_info info;
	const char marker[] = "[case-061] failing gf_list_new allocation\n";
	const char marker_index[] = "[case-061] failing indexed gf_malloc allocation\n";
	const char *fail_index_env;
	unsigned long fail_index;

	resolve_gf_malloc();
	if (!real_gf_malloc) {
		errno = ENOMEM;
		return NULL;
	}

	caller = __builtin_return_address(0);
	if (getenv("CASE061_FAIL_GF_LIST_NEW")
	    && dladdr(caller, &info)
	    && info.dli_sname
	    && !strcmp(info.dli_sname, "gf_list_new")) {
		write(STDERR_FILENO, marker, sizeof(marker) - 1);
		errno = ENOMEM;
		return NULL;
	}

	fail_index_env = getenv("CASE061_FAIL_GF_MALLOC_INDEX");
	if (fail_index_env && fail_index_env[0]) {
		gf_malloc_count++;
		fail_index = strtoul(fail_index_env, NULL, 10);
		if (fail_index && gf_malloc_count == fail_index) {
			write(STDERR_FILENO, marker_index, sizeof(marker_index) - 1);
			errno = ENOMEM;
			return NULL;
		}
	}

	return real_gf_malloc(size);
}
