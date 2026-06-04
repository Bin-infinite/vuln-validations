#include <stdio.h>

#include "libavfilter/avfilter.h"
#include "libavfilter/buffersink.h"
#include "libavfilter/buffersrc.h"
#include "libavutil/pixfmt.h"

int main(void)
{
    AVFilterGraph *graph = avfilter_graph_alloc();
    AVFilterContext *src = NULL;
    AVFilterContext *w3fdif = NULL;
    AVFilterContext *sink = NULL;
    char args[256];
    int ret;

    if (!graph)
        return 2;

    snprintf(args, sizeof(args),
             "video_size=1073741816x4:pix_fmt=%d:time_base=1/25:pixel_aspect=1/1",
             AV_PIX_FMT_GRAY16LE);

    ret = avfilter_graph_create_filter(&src, avfilter_get_by_name("buffer"),
                                       "src", args, NULL, graph);
    if (ret < 0) {
        fprintf(stderr, "buffer create failed: %d\n", ret);
        avfilter_graph_free(&graph);
        return 3;
    }

    ret = avfilter_graph_create_filter(&w3fdif, avfilter_get_by_name("w3fdif"),
                                       "w3fdif", NULL, NULL, graph);
    if (ret < 0) {
        fprintf(stderr, "w3fdif create failed: %d\n", ret);
        avfilter_graph_free(&graph);
        return 4;
    }

    ret = avfilter_graph_create_filter(&sink, avfilter_get_by_name("buffersink"),
                                       "sink", NULL, NULL, graph);
    if (ret < 0) {
        fprintf(stderr, "buffersink create failed: %d\n", ret);
        avfilter_graph_free(&graph);
        return 5;
    }

    ret = avfilter_link(src, 0, w3fdif, 0);
    if (ret >= 0)
        ret = avfilter_link(w3fdif, 0, sink, 0);
    if (ret < 0) {
        fprintf(stderr, "link failed: %d\n", ret);
        avfilter_graph_free(&graph);
        return 6;
    }

    ret = avfilter_graph_config(graph, NULL);
    fprintf(stderr, "avfilter_graph_config returned %d\n", ret);

    avfilter_graph_free(&graph);
    return ret < 0 ? 1 : 0;
}
