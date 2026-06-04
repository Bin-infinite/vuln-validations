#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "/home/kery-qi/yf/radare2-latest-1c97488/shlr/java/class.c"

static const ut8 init_class[] = {
	0xca, 0xfe, 0xba, 0xbe,
	0x00, 0x00, 0x00, 0x34,
	0x00, 0x02,
	0x01, 0x00, 0x0f,
	'L', 'i', 'n', 'e', 'N', 'u', 'm', 'b', 'e', 'r', 'T', 'a', 'b', 'l', 'e',
	0x00, 0x01,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00, 0x00,
	0x00
};

int main(void) {
	RBinJavaObj bin;
	memset (&bin, 0, sizeof (bin));
	if (!r_bin_java_new_bin (&bin, 0, NULL, init_class, sizeof (init_class))) {
		fprintf (stderr, "failed to initialize Java parser state\n");
		return 2;
	}
	ut8 *attr = (ut8 *)malloc (6);
	if (!attr) {
		return 3;
	}
	memset (attr, 0, 6);
	attr[1] = 1;
	RBinJavaAttrInfo *parsed = r_bin_java_line_number_table_attr_new (&bin, attr, 6, 0x100);
	fprintf (stderr, "parsed=%p\n", (void *)parsed);
	free (attr);
	return parsed ? 0 : 1;
}
