#include <stdio.h>

#include <gpac/isomedia.h>
#include <gpac/setup.h>

int main(int argc, char **argv)
{
	GF_ISOFile *src;
	GF_ISOFile *dst;
	GF_Err e;

	if (argc != 3) {
		fprintf(stderr, "usage: %s source.mp4 dest.mp4\n", argv[0]);
		return 2;
	}

	gf_sys_init(GF_MemTrackerNone, NULL);

	src = gf_isom_open(argv[1], GF_ISOM_OPEN_READ, NULL);
	if (!src) {
		fprintf(stderr, "failed to open source %s\n", argv[1]);
		gf_sys_close();
		return 3;
	}

	dst = gf_isom_open(argv[2], GF_ISOM_OPEN_WRITE, NULL);
	if (!dst) {
		fprintf(stderr, "failed to open destination %s\n", argv[2]);
		gf_isom_delete(src);
		gf_sys_close();
		return 4;
	}

	e = gf_isom_clone_track(src, 1, dst, 0, NULL);
	fprintf(stderr, "gf_isom_clone_track returned %d\n", e);

	gf_isom_delete(dst);
	gf_isom_delete(src);
	gf_sys_close();
	return e ? 5 : 0;
}
