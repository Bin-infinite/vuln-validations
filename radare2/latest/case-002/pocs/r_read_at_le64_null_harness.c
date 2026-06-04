#include <stdio.h>
#include <stdlib.h>

#include "r_endian.h"

__attribute__((noinline))
static ut64 call_r_read_at_le64(const void *src, size_t offset) {
	return r_read_at_le64 (src, offset);
}

int main(int argc, char **argv) {
	size_t offset = argc > 1 ? strtoull (argv[1], NULL, 0) : 1;
	const void *src = NULL;
	ut64 value = call_r_read_at_le64 (src, offset);
	printf ("value=%" PFMT64x "\n", value);
	return 0;
}
