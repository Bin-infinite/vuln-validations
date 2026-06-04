#include <r_util/r_print.h>

int main(void) {
	RPrint *p = r_print_new ();
	if (!p) {
		return 2;
	}
	ut8 buf[16] = {0};
	(void)r_print_format2 (p, 0, buf, sizeof (buf), "b[2147483647]X", R_PRINT_JSON, NULL, NULL);
	r_print_free (p);
	return 0;
}
