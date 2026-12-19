#include <stddef.h>
#include "m2c_prelude.h"
#include "render_node_graph.h"
#include "resource_translation_context.h"

typedef struct { u8 prefix[0x1C]; void **timelines; } SceneGraph;
typedef struct { u8 prefix[8]; SceneGraph *graph; u8 *resource; } SceneAssets;
typedef struct {
    u8 side_owner;
    u8 mode;
    u8 pad02[2];
    s8 side;
    u8 pad05[0xF];
    RenderRecordNode *start, *mode_first, *mode_second, *mode_third;
    RenderRecordNode *entry_a, *entry_b, *entry_c, *mode_fourth, *mode_fifth;
} InitialNodes;
typedef union {
    struct { u32 lower[8]; f32 upper; } transfer;
    u128 alignment;
    s16 shorts[18];
} InitialTimelineTable;
typedef char CopyThirtySixBytes[(sizeof(((InitialTimelineTable *)0)->transfer) == 36) ? 1 : -1];
typedef char WorkModeAt01[offsetof(InitialNodes,mode) == 1 ? 1 : -1];
typedef char WorkSideAt04[offsetof(InitialNodes,side) == 4 ? 1 : -1];
typedef char WorkNodesAt14[offsetof(InitialNodes,start) == 0x14 ? 1 : -1];
typedef char WorkLastAt34[offsetof(InitialNodes,mode_fifth) == 0x34 ? 1 : -1];
typedef char ResourceAt0C[offsetof(SceneAssets,resource) == 0xC ? 1 : -1];
typedef char TimelineTableAt1C[offsetof(SceneGraph,timelines) == 0x1C ? 1 : -1];
extern u8 *D_0047081C;
extern s32 D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern const InitialTimelineTable D_00453430;

void FUN_00281a40(u8 *raw)
{
    InitialNodes *work = (InitialNodes *)raw;
    SceneAssets *assets = (SceneAssets *)D_0047081C;
    InitialTimelineTable table;
    s32 side;
    u8 *resource;
    table.transfer = D_00453430.transfer;
    side = work->side;
    resource = assets->resource;
    D_00470704 = (s32)(uintptr_t)resource;
    D_0047070C = 0x6000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x6000);
    D_00470238 = 0;
    side = (s16)side * 2;

    work->start = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[0] + side))], 0.0f);
    work->entry_a = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[2] + side))], 0.0f);
    work->entry_b = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[4] + side))], 0.0f);
    work->entry_c = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[6] + side))], 0.0f);
    if (work->mode != 2) {
        work->mode_first = 0;
        work->mode_second = 0;
        work->mode_third = 0;
        work->mode_fourth = 0;
        work->mode_fifth = 0;
    } else {
        work->mode_first = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[8] + side))], 0.0f);
        work->mode_second = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[10] + side))], 0.0f);
        work->mode_third = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[12] + side))], 0.0f);
        work->mode_fourth = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[14] + side))], 0.0f);
        work->mode_fifth = acquire_render_record_node(assets->graph->timelines[(*(const s16 *)((const u8 *)&table.shorts[16] + side))], 0.0f);
    }
}
