#include <stdint.h>
#include <stdio.h>

#include <gnutls/crypto.h>
#include <gnutls/gnutls.h>

int main(void)
{
	uint8_t digest[64];
	static const uint8_t key[16] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
	};
	int ret;

	ret = gnutls_global_init();
	if (ret < 0) {
		fprintf(stderr, "gnutls_global_init failed: %d\n", ret);
		return 2;
	}

	ret = gnutls_hmac_fast(GNUTLS_MAC_SHA256, key, sizeof(key), NULL, 1,
			       digest);
	fprintf(stderr, "gnutls_hmac_fast returned: %d\n", ret);

	gnutls_global_deinit();
	return ret == 0 ? 0 : 1;
}
