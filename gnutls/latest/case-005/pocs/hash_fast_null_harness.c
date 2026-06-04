#include <stdint.h>
#include <stdio.h>

#include <gnutls/gnutls.h>
#include <gnutls/crypto.h>

int main(void)
{
	unsigned char digest[64] = {0};
	int ret;

	ret = gnutls_global_init();
	if (ret < 0) {
		fprintf(stderr, "gnutls_global_init failed: %s\n",
			gnutls_strerror(ret));
		return 2;
	}

	fprintf(stderr,
		"calling gnutls_hash_fast(SHA256, NULL, 64, digest)\n");
	ret = gnutls_hash_fast(GNUTLS_DIG_SHA256, NULL, 64, digest);
	fprintf(stderr, "gnutls_hash_fast returned %d\n", ret);

	gnutls_global_deinit();
	return ret == 0 ? 0 : 1;
}
