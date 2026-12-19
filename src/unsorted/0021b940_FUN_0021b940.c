#include "m2c_prelude.h"

typedef struct RenderGraph RenderGraph;
typedef struct {
    RenderGraph *primary;
    RenderGraph *secondary;
} RenderGraphPair;
typedef struct {
    u8 pad[0x30];
    RenderGraphPair graphs;
} RenderTask;
typedef struct {
    u8 pad[0xee8];
    RenderTask *task;
} RenderOwner;

extern RenderOwner *D_0046FDFC;
extern void collect_render_node_graph(RenderGraph *, s32);

void FUN_0021b940(void)
{
    RenderTask *task = D_0046FDFC->task;
    if (task != 0) {
        volatile RenderGraphPair *graphs = &task->graphs;
        RenderGraph *graph = graphs->primary;
        if (graph != 0)
            collect_render_node_graph(graph, 1);
        graphs->primary = 0;
        graph = graphs->secondary;
        if (graph != 0)
            collect_render_node_graph(graph, 1);
        graphs->secondary = 0;
    }
}
