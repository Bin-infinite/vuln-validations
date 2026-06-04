#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <gpac/scene_manager.h>
#include <gpac/scenegraph.h>
#include <gpac/tools.h>

static Bool script_action(void *cbk, GF_JSAPIActionType type, GF_Node *node, GF_JSAPIParam *param)
{
	(void) cbk;
	(void) node;

	if (!param) return GF_FALSE;

	switch (type) {
	case GF_JSAPI_OP_GET_TIME:
	case GF_JSAPI_OP_GET_SPEED:
	case GF_JSAPI_OP_GET_FPS:
		param->time = 0.0;
		return GF_TRUE;
	case GF_JSAPI_OP_RESOLVE_URI:
		if (param->uri.url) {
			param->uri.url = gf_strdup(param->uri.url);
			return param->uri.url ? GF_TRUE : GF_FALSE;
		}
		return GF_FALSE;
	case GF_JSAPI_OP_MESSAGE:
		if (param->info.msg) fprintf(stderr, "script message: %s\n", param->info.msg);
		return GF_TRUE;
	default:
		return GF_FALSE;
	}
}

int main(int argc, char **argv)
{
	GF_Err e;
	GF_SceneGraph *sg;
	GF_SceneManager *ctx;
	GF_SceneLoader load;

	if (argc != 2) {
		fprintf(stderr, "usage: %s input.bt\n", argv[0]);
		return 2;
	}

	e = gf_sys_init(GF_MemTrackerNone, NULL);
	if (e) {
		fprintf(stderr, "gf_sys_init failed: %s\n", gf_error_to_string(e));
		return 2;
	}
	gf_opts_set_key("temp", "static-jsrt", "true");

	sg = gf_sg_new();
	if (!sg) {
		fprintf(stderr, "gf_sg_new failed\n");
		gf_sys_close();
		return 2;
	}
	gf_sg_set_script_action(sg, script_action, NULL);

	ctx = gf_sm_new(sg);
	if (!ctx) {
		fprintf(stderr, "gf_sm_new failed\n");
		gf_sg_del(sg);
		gf_sys_close();
		return 2;
	}

	memset(&load, 0, sizeof(load));
	load.ctx = ctx;
	load.fileName = argv[1];
	load.flags = GF_SM_LOAD_FOR_PLAYBACK;

	e = gf_sm_load_init(&load);
	if (!e) e = gf_sm_load_run(&load);
	gf_sm_load_done(&load);

	if (e) fprintf(stderr, "scene load failed: %s\n", gf_error_to_string(e));

	gf_sm_del(ctx);
	gf_sg_del(sg);
	gf_sys_close();
	return e ? 1 : 0;
}
