#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <r_util/r_str.h>

int main(void) {
	char *input = calloc (1, 2);
	if (!input) {
		return 2;
	}

	input[0] = '\0';
	input[1] = '\0';

	int newlen = 0;
	char *out = r_str_word_get0set (input, INT_MAX, 0, "AA", &newlen);
	printf ("out=%p newlen=%d\n", (void *)out, newlen);
	free (out);
	free (input);
	return 0;
}
