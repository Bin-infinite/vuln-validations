#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

#include <r_util/r_print.h>

int main(void) {
	const size_t map_size = (size_t)INT_MAX + 1U;
	ut8 *buf = mmap(NULL, map_size, PROT_READ | PROT_WRITE,
		MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
	if (buf == MAP_FAILED) {
		perror("mmap");
		return 2;
	}

	buf[INT_MAX - 1] = 0x41;
	buf[INT_MAX] = 0x42;

	RPrint print = {0};

	/*
	 * The first field advances r_print_format's internal int offset to
	 * INT_MAX - 1 in a non-printing byte-array field. The second field
	 * reaches r_print_format_hexpairs(), where i + j overflows when j == 2.
	 */
	int ret = r_print_format(&print, 0, buf, INT_MAX,
		"[2147483646]b[3]X", R_PRINT_DOT, NULL, NULL);

	munmap(buf, map_size);
	return ret < 0 ? 1 : 0;
}
