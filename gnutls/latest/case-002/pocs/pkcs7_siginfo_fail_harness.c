#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define doit pkcs7_gen_unused_doit
#include "/home/kery-qi/yf/gnutls-latest-scratch/tests/pkcs7-gen.c"
#undef doit

int debug = 0;
int error_count = 0;
int break_on_error = 0;

void _fail(const char *format, ...)
{
	va_list ap;

	va_start(ap, format);
	vfprintf(stderr, format, ap);
	va_end(ap);
	exit(2);
}

static size_t alloc_count;
static size_t fail_after;

static int should_fail(void)
{
	alloc_count++;
	return fail_after != 0 && alloc_count == fail_after;
}

static void *fail_malloc(size_t size)
{
	if (should_fail())
		return NULL;
	return malloc(size);
}

static void *fail_calloc(size_t nmemb, size_t size)
{
	if (should_fail())
		return NULL;
	return calloc(nmemb, size);
}

static void *fail_realloc(void *ptr, size_t size)
{
	if (should_fail())
		return NULL;
	return realloc(ptr, size);
}

static char *fail_strdup(const char *str)
{
	size_t len;
	char *ret;

	if (str == NULL)
		return NULL;
	if (should_fail())
		return NULL;

	len = strlen(str) + 1;
	ret = malloc(len);
	if (ret != NULL)
		memcpy(ret, str, len);
	return ret;
}

static void install_failing_allocators(void)
{
	const char *env = getenv("FAIL_AFTER");

	if (env != NULL)
		fail_after = strtoull(env, NULL, 10);

	alloc_count = 0;
	gnutls_malloc = fail_malloc;
	gnutls_calloc = fail_calloc;
	gnutls_realloc = fail_realloc;
	gnutls_strdup = fail_strdup;
	gnutls_free = free;
}

static void fixed_time_init(void)
{
	gnutls_global_set_time_function(mytime);
}

static int build_imported_pkcs7(gnutls_pkcs7_t *imported, gnutls_datum_t *out)
{
	gnutls_privkey_t pkey = NULL;
	gnutls_x509_crt_t crt = NULL;
	gnutls_pkcs7_t pkcs7 = NULL;
	gnutls_pkcs7_attrs_t list1 = NULL;
	gnutls_pkcs7_attrs_t list2 = NULL;
	gnutls_datum_t data1 = { (unsigned char *)"xxx", 3 };
	gnutls_datum_t data2 = { (unsigned char *)"yyyy", 4 };
	gnutls_datum_t data3 = { (unsigned char *)"aaaaa", 5 };
	int ret;

	memset(out, 0, sizeof(*out));
	*imported = NULL;

	ret = gnutls_privkey_init(&pkey);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_x509_crt_init(&crt);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_privkey_import_x509_raw(pkey, &key, GNUTLS_X509_FMT_PEM, 0, 0);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_x509_crt_import(crt, &cert, GNUTLS_X509_FMT_PEM);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_pkcs7_init(&pkcs7);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_pkcs7_add_attr(&list1, "1.2.3.4", &data1,
				    GNUTLS_PKCS7_ATTR_ENCODE_OCTET_STRING);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_pkcs7_add_attr(&list1, "2.3.4", &data2,
				    GNUTLS_PKCS7_ATTR_ENCODE_OCTET_STRING);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_pkcs7_add_attr(&list2, "2.3.4", &data3,
				    GNUTLS_PKCS7_ATTR_ENCODE_OCTET_STRING);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_pkcs7_sign(pkcs7, crt, pkey, &data3, list1, list2,
				GNUTLS_DIG_SHA256, 0);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_pkcs7_export2(pkcs7, GNUTLS_X509_FMT_PEM, out);
	if (ret < 0)
		goto cleanup;

	gnutls_pkcs7_deinit(pkcs7);
	pkcs7 = NULL;

	ret = gnutls_pkcs7_init(imported);
	if (ret < 0)
		goto cleanup;
	ret = gnutls_pkcs7_import(*imported, out, GNUTLS_X509_FMT_PEM);
	if (ret < 0)
		goto cleanup;

cleanup:
	gnutls_pkcs7_attrs_deinit(list1);
	gnutls_pkcs7_attrs_deinit(list2);
	if (pkcs7 != NULL)
		gnutls_pkcs7_deinit(pkcs7);
	if (crt != NULL)
		gnutls_x509_crt_deinit(crt);
	if (pkey != NULL)
		gnutls_privkey_deinit(pkey);
	return ret;
}

int main(void)
{
	gnutls_pkcs7_t pkcs7 = NULL;
	gnutls_pkcs7_signature_info_st info;
	gnutls_datum_t out;
	int ret;

	fixed_time_init();
	ret = build_imported_pkcs7(&pkcs7, &out);
	if (ret < 0) {
		fprintf(stderr, "setup failed: %s\n", gnutls_strerror(ret));
		return 2;
	}

	install_failing_allocators();
	ret = gnutls_pkcs7_get_signature_info(pkcs7, 0, &info);
	fprintf(stderr, "get_signature_info ret=%d (%s), fail_after=%zu, alloc_count=%zu\n",
		ret, gnutls_strerror(ret), fail_after, alloc_count);
	if (ret == 0)
		gnutls_pkcs7_signature_info_deinit(&info);

	gnutls_pkcs7_deinit(pkcs7);
	gnutls_free(out.data);
	return ret < 0 ? 1 : 0;
}
