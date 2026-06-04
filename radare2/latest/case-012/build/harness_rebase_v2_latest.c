#include <fcntl.h>
#include <unistd.h>

#define R2_PLUGIN_INCORE 1
#define r_io_plugin_dsc harness_r_io_plugin_dsc
#include "/home/kery-qi/yf/radare2-latest-1c97488/libr/io/p/io_dsc.c"
#undef r_io_plugin_dsc

int main(int argc, char **argv) {
	if (argc != 2) {
		return 2;
	}

	ut8 buf[16] = {0};
	ut16 page_starts[1] = {0};
	RIODscSlice slice = {0};
	RDyldRebaseInfo2 info = {0};

	slice.fd = open (argv[1], O_RDONLY);
	if (slice.fd < 0) {
		return 3;
	}
	slice.start = 0;
	slice.end = 0x1000;

	info.version = 2;
	info.start_of_data = 0;
	info.page_size = 0;
	info.page_starts = page_starts;
	info.page_starts_count = 1;
	info.delta_mask = 0xf0;
	info.delta_shift = 2;
	info.value_mask = ~info.delta_mask;

	rebase_bytes_v2 (&slice, &info, buf, 0, 8, 0);
	close (slice.fd);
	return 0;
}
