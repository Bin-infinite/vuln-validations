#include <stdio.h>
#include <string.h>

#include <gpac/scenegraph_vrml.h>
#include <gpac/tools.h>
#include <gpac/nodes_mpeg4.h>
#include "src/quickjs/quickjs.h"
#include "src/scenegraph/qjs_common.h"

typedef struct __gf_js_field GF_JSField;
void gf_sg_script_to_node_field(JSContext *c, JSValue val, GF_FieldInfo *field, GF_Node *owner, GF_JSField *parent);

int main(void)
{
	GF_Err e;
	JSContext *ctx;
	JSValue failing_value;
	GF_FieldInfo field;
	SFString target;

	e = gf_sys_init(GF_MemTrackerNone, NULL);
	if (e) {
		fprintf(stderr, "gf_sys_init failed: %s\n", gf_error_to_string(e));
		return 2;
	}

	ctx = gf_js_create_context();
	if (!ctx) {
		fprintf(stderr, "gf_js_create_context failed\n");
		gf_sys_close();
		return 2;
	}

	failing_value = JS_EXCEPTION;

	memset(&field, 0, sizeof(field));
	memset(&target, 0, sizeof(target));
	target.buffer = gf_strdup("seed");
	field.fieldType = GF_SG_VRML_SFSTRING;
	field.far_ptr = &target;
	field.name = "title";

	fprintf(stderr, "case049: before gf_sg_script_to_node_field\n");
	gf_sg_script_to_node_field(ctx, failing_value, &field, NULL, NULL);
	fprintf(stderr, "case049: after gf_sg_script_to_node_field buffer=%s\n", target.buffer ? target.buffer : "(null)");

	if (target.buffer) gf_free(target.buffer);
	gf_js_delete_context(ctx);
	gf_sys_close();
	return 0;
}
