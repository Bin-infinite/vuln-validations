#include <string.h>

#include <gpac/internal/isomedia_dev.h>
#include <gpac/list.h>

int main(void)
{
	GF_MovieBox moov;

	memset(&moov, 0, sizeof(moov));
	moov.trackList = gf_list_new();
	if (!moov.trackList) {
		return 2;
	}

	(void) GetESD(&moov, 1, 1, NULL);

	gf_list_del(moov.trackList);
	return 0;
}
