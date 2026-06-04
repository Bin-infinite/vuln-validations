#include <gnutls/crypto.h>
#include <gnutls/gnutls.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
	unsigned char digest[64];
	const unsigned char key[16] = "0123456789abcdef";
	const unsigned char text[8] = "ABCDEFG";
	const char *mode = argc > 1 ? argv[1] : "key-null";

	if (gnutls_global_init() < 0)
		return 2;

	memset(digest, 0, sizeof(digest));

	if (strcmp(mode, "key-null") == 0) {
		return gnutls_hmac_fast(GNUTLS_MAC_SHA1, NULL, 16, text,
					sizeof(text), digest);
	}
	if (strcmp(mode, "text-null") == 0) {
		return gnutls_hmac_fast(GNUTLS_MAC_SHA1, key, sizeof(key),
					NULL, sizeof(text), digest);
	}
	if (strcmp(mode, "digest-null") == 0) {
		return gnutls_hmac_fast(GNUTLS_MAC_SHA1, key, sizeof(key),
					text, sizeof(text), NULL);
	}

	fprintf(stderr, "usage: %s [key-null|text-null|digest-null]\n", argv[0]);
	gnutls_global_deinit();
	return 1;
}
