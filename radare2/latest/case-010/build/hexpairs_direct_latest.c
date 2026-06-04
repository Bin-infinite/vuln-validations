#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

#include "/home/kery-qi/yf/radare2-latest-1c97488/libr/util/format.c"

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
	RPrintFormat pf = {0};
	pf.p = &print;
	pf.mode = R_PRINT_DOT;
	int ret = r_print_format_hexpairs(&pf, NULL, 0, buf, INT_MAX - 1, 3);

	munmap(buf, map_size);
	return ret < 0 ? 1 : 0;
}
