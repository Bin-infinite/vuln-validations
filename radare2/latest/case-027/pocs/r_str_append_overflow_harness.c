#define _GNU_SOURCE

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <r_util.h>

static int make_memfd_page(const char *name, int zero_last_byte) {
	int fd = (int)syscall (SYS_memfd_create, name, MFD_CLOEXEC);
	if (fd < 0) {
		perror ("memfd_create");
		return -1;
	}
	long page_size = sysconf (_SC_PAGESIZE);
	if (page_size <= 0) {
		perror ("sysconf");
		close (fd);
		return -1;
	}
	char *page = malloc ((size_t)page_size);
	if (!page) {
		perror ("malloc");
		close (fd);
		return -1;
	}
	memset (page, 'B', (size_t)page_size);
	if (zero_last_byte) {
		page[page_size - 1] = '\0';
	}
	if (write (fd, page, (size_t)page_size) != page_size) {
		perror ("write");
		free (page);
		close (fd);
		return -1;
	}
	free (page);
	return fd;
}

static char *map_intmax_string(void) {
	long page_size = sysconf (_SC_PAGESIZE);
	if (page_size <= 0 || (INT_MAX % page_size) != page_size - 1) {
		fprintf (stderr, "unsupported page size: %ld\n", page_size);
		return NULL;
	}

	const size_t total = (size_t)INT_MAX + 1U;
	const size_t pages = total / (size_t)page_size;
	int full_fd = make_memfd_page ("r_str_append_full", 0);
	int last_fd = make_memfd_page ("r_str_append_last", 1);
	if (full_fd < 0 || last_fd < 0) {
		if (full_fd >= 0) {
			close (full_fd);
		}
		if (last_fd >= 0) {
			close (last_fd);
		}
		return NULL;
	}

	char *base = mmap (NULL, total, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
	if (base == MAP_FAILED) {
		perror ("reserve mmap");
		close (full_fd);
		close (last_fd);
		return NULL;
	}
	for (size_t i = 0; i + 1 < pages; i++) {
		void *addr = base + (i * (size_t)page_size);
		if (mmap (addr, (size_t)page_size, PROT_READ, MAP_PRIVATE | MAP_FIXED, full_fd, 0) == MAP_FAILED) {
			perror ("page mmap");
			munmap (base, total);
			close (full_fd);
			close (last_fd);
			return NULL;
		}
	}
	void *last = base + ((pages - 1) * (size_t)page_size);
	if (mmap (last, (size_t)page_size, PROT_READ, MAP_PRIVATE | MAP_FIXED, last_fd, 0) == MAP_FAILED) {
		perror ("last mmap");
		munmap (base, total);
		close (full_fd);
		close (last_fd);
		return NULL;
	}
	close (full_fd);
	close (last_fd);
	return base;
}

int main(void) {
	char *huge = map_intmax_string ();
	if (!huge) {
		return 2;
	}
	char *prefix = strdup ("A");
	if (!prefix) {
		perror ("strdup");
		return 2;
	}
	char *out = r_str_append (prefix, huge);
	free (out);
	return 0;
}
