#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

#include <r_util.h>

static const char *g_str;
static const char *g_key;
static const char *g_val;
static int g_armed;

static size_t real_strlen_small(const char *s) {
	size_t n = 0;
	while (s[n]) {
		n++;
	}
	return n;
}

size_t strlen(const char *s) {
	if (g_armed) {
		if (s == g_key) {
			return 1;
		}
		if (s == g_val) {
			return 32;
		}
		if (s == g_str) {
			return (size_t)INT_MAX - 8;
		}
	}
	return real_strlen_small(s);
}

int main(void) {
	char *input = malloc(2);
	if (!input) {
		return 2;
	}
	input[0] = 'A';
	input[1] = 0;

	const char *key = "A";
	const char *val = "BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB";

	g_str = input;
	g_key = key;
	g_val = val;
	g_armed = 1;
	char *result = r_str_replace(input, key, val, 1);
	g_armed = 0;

	free(result);
	return 0;
}
