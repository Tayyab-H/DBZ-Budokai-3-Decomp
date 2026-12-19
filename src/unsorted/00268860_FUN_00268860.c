#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u8 reserved[0x14];
    void **models;
    void *table_18;
    void **tracks;
} DemoGraph;

typedef struct {
    void *requests[2];
    DemoGraph *graph;
    s32 context;
    void *task;
} DemoOwner;

typedef struct {
    void *main_node;
    void *last_nodes[2];
    void *model_node;
    void *side_nodes[3];
    void *loop_nodes[4];
    void *pair_nodes[2];
    void *extra_nodes[2];
    void *reserved_3c;
    void *last_track;
} DemoNodes;

typedef char DemoTracksOffset[(offsetof(DemoGraph, tracks) == 0x1C) ? 1 : -1];
typedef char DemoLastOffset[(offsetof(DemoNodes, last_track) == 0x40) ? 1 : -1];

extern DemoOwner *D_004707DC;
extern s32 D_00470704, D_00470708, D_0047070C, D_00470238;
void set_resource_translation_context(s32, s32);
void *acquire_render_record_node(void *, f32);
void *build_render_node_from_source(void *, f32);

static inline void select_context(DemoOwner *owner)
{
    s32 context = owner->context;
    D_00470704 = context;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(context, 0x1000);
    D_00470238 = 0;
}

void FUN_00268860(DemoNodes *nodes)
{
    DemoOwner *owner;
    DemoOwner *sequence_owner;
    s32 index;
    u8 *next;

    owner = D_004707DC;
    select_context(owner);
    nodes->main_node = acquire_render_record_node(owner->graph->tracks[0], 0.0f);
    nodes->pair_nodes[0] = acquire_render_record_node(owner->graph->tracks[9], 0.0f);
    nodes->pair_nodes[1] = acquire_render_record_node(owner->graph->tracks[12], 0.0f);

    owner = D_004707DC;
    select_context(owner);
    nodes->model_node = build_render_node_from_source(owner->graph->models[0], 0.0f);
    nodes->side_nodes[0] = acquire_render_record_node(owner->graph->tracks[46], 0.0f);
    nodes->side_nodes[1] = acquire_render_record_node(owner->graph->tracks[42], 0.0f);
    nodes->side_nodes[2] = acquire_render_record_node(owner->graph->tracks[44], 0.0f);

    sequence_owner = D_004707DC;
    select_context(sequence_owner);
    nodes->extra_nodes[0] = acquire_render_record_node(sequence_owner->graph->tracks[15], 0.0f);
    nodes->extra_nodes[1] = acquire_render_record_node(sequence_owner->graph->tracks[18], 0.0f);
    index = 0;
    next = (u8 *)nodes;
    do {
        *(void **)(next + 0x1C) = acquire_render_record_node(sequence_owner->graph->tracks[(u32)(index + 24)], 0.0f);
        ++index;
        next += sizeof(void *);
    } while (index < 4);
    nodes->last_track = acquire_render_record_node(sequence_owner->graph->tracks[28], 0.0f);

    owner = D_004707DC;
    select_context(owner);
    nodes->last_nodes[0] = acquire_render_record_node(owner->graph->tracks[6], 0.0f);
    nodes->last_nodes[1] = acquire_render_record_node(owner->graph->tracks[3], 0.0f);
}
