#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <gpac/scenegraph.h>
#include <gpac/scenegraph_svg.h>
#include <gpac/svg_types.h>

int main(void)
{
	SVG_StrokeDashArray dash;
	GF_FieldInfo info;
	char value[] = "1";
	GF_Err e;

	memset(&dash, 0, sizeof(dash));
	memset(&info, 0, sizeof(info));
	info.fieldType = SVG_StrokeDashArray_datatype;
	info.far_ptr = &dash;
	info.name = "stroke-dasharray";

	setenv("CASE061_FAIL_GF_MALLOC_INDEX", "4", 1);
	e = gf_svg_parse_attribute(NULL, &info, value, 0);
	fprintf(stderr, "gf_svg_parse_attribute returned %d\n", e);
	return e ? 1 : 0;
}
