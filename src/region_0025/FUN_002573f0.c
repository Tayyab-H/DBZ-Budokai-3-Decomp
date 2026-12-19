#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderNode RenderNode;
typedef struct RenderSource RenderSource;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct Node Node;
typedef struct ResultTask ResultTask;
typedef struct tcb_record tcb_record;
typedef struct ResultRenderTask ResultRenderTask;
typedef struct RenderSearchNode {
  u8 *resource;
  u8 reserved[8];
  s32 type;
  u8 unused[0x18];
  struct RenderSearchNode *next;
  struct RenderSearchNode *child;
} RenderSearchNode;

typedef struct { RenderSearchNode search; u8 *payload; } ResultRenderEntry;

typedef void (*ResultStep)(tcb_record *);
typedef void (*ResultRenderStep)(tcb_record *);

typedef struct {
    u8 pad00[4];
    RenderNode *primary;
    RenderNode *banner;
    RenderNode *main_nodes[2];
    RenderNode *overlays[2];
    RenderNode *transitions[2];
    RenderNode *final_node;
    u8 pad28[4];
    RenderNode *tail_nodes[2];
} ResultRenderState;

struct ResultRenderTask {
    u8 pad00[0x1C];
    ResultRenderStep step;
    u8 pad20[0x10];
    ResultRenderState nodes;
};

typedef struct {
    ResultRenderTask *render_task;
    s32 phase;
    u32 active_sides;
    f32 time;
    u8 pad10[4];
    f32 duration;
    f32 side_times[2];
    u8 pad20[8];
    f32 side_values[2];
    s16 variants[2];
    s16 characters[2];
} ResultState;

struct ResultTask {
    u8 pad00[0x1C];
    ResultStep step;
    u8 pad20[0x10];
    ResultState state;
};

typedef struct {
    u8 pad00[0x14];
    RenderSource **sources;
} ResultAssets;

typedef struct {
    u8 pad00[0xE60];
    u8 *translation_base;
    u8 padE64[4];
    ResultAssets *assets;
} ResultAssetContext;

typedef struct {
    u8 pad00[0x88EC];
    s32 paused;
} ResultModalContext;

typedef char ResultTaskStateOffset[(offsetof(ResultTask, state) == 0x30) ? 1 : -1];
typedef char ResultRenderStateOffset[(offsetof(ResultRenderTask, nodes) == 0x30) ? 1 : -1];
typedef char ResultCharacterOffset[(offsetof(ResultState, characters) == 0x34) ? 1 : -1];
typedef char ResultTransitionOffset[(offsetof(ResultRenderState, transitions) == 0x1C) ? 1 : -1];
typedef char ResultTailOffset[(offsetof(ResultRenderState, tail_nodes) == 0x2C) ? 1 : -1];
typedef char RenderPayloadOffset[(offsetof(ResultRenderEntry, payload) == 0x30) ? 1 : -1];

void FUN_002544a0(u8 *, s32);
RenderSearchNode *FUN_00259cc0(RenderSearchNode *, s32);
void FUN_002570a0(tcb_record *);
void FUN_00256bf0(tcb_record *);
void advance_render_animation_node(RenderRecordNode *, f32);
RenderNode *build_render_node_from_source(RenderSource *, f32);
void collect_render_node_graph(CollectRenderNode *, s32);
s32 find_character_animation_scale_key_index(s32);
void set_render_record_value(Node *, s32, f32);
void set_resource_translation_context(u8 *, s32);
void update_render_animation_node(RenderRecordNode *);

extern ResultAssetContext *D_0046FDFC;
extern ResultModalContext *D_00470570;
extern s32 D_00470238, D_00470708, D_0047070C;
extern u8 *D_00470704;
extern f32 D_00470710;

void FUN_002573f0(tcb_record *record)
{
    ResultTask *task = (ResultTask *)record;
    ResultAssetContext *assets = D_0046FDFC;
    ResultState *state = &task->state;
    ResultRenderState *nodes = &state->render_task->nodes;
    ResultRenderTask *render_task;
    s32 paused;
    u8 *base;
    s32 scale;
    u8 *clock_cursor;
    u8 *nodes_cursor;
    s32 side;
    u8 *character_cursor;

    if (D_00470570 != 0)
        paused = D_00470570->paused;
    else
        paused = 0;
    if (paused != 0)
        return;

    state->time += D_00470710;
    base = assets->translation_base;
    D_00470704 = base;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(base, 0x04000000);
    D_00470238 = 0;

    advance_render_animation_node((RenderRecordNode *)nodes->banner, 1.0f);
    set_render_record_value((Node *)nodes->primary, 1, state->time);
    update_render_animation_node((RenderRecordNode *)nodes->primary);

    {
        s32 i = 0;
        do {
            RenderSearchNode *found;
            if (find_character_animation_scale_key_index(state->characters[i]) & 1)
                found = FUN_00259cc0((RenderSearchNode *)nodes->primary, 0xF);
            else
                found = FUN_00259cc0((RenderSearchNode *)nodes->primary, 0xE);
            if (found != 0)
                FUN_002544a0(((ResultRenderEntry *)found)->payload, state->characters[i]);
            ++i;
        } while (i < 2);
    }

    {
        side = 0;
        character_cursor = (u8 *)state;
        clock_cursor = (u8 *)state;
        nodes_cursor = (u8 *)nodes;
        do {
            u32 bit;
            scale = find_character_animation_scale_key_index((*(s16 *)(character_cursor + offsetof(ResultState, characters))));
            bit = 1u << side;
            if (state->active_sides & bit) {
                f32 side_time = *(f32 *)(clock_cursor + offsetof(ResultState, side_times)) + D_00470710;
                *(f32 *)(clock_cursor + offsetof(ResultState, side_times)) = side_time;
                if (side_time < 10.0f) {
                    advance_render_animation_node((RenderRecordNode *)(*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, transitions))), 1.0f);
                } else {
                    s32 variant;
                    state->active_sides ^= bit;
                    *(f32 *)(clock_cursor + offsetof(ResultState, side_times)) = 0.0f;
                    set_render_record_value((Node *)(*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, transitions))), 1, 0.0f);
                    collect_render_node_graph((CollectRenderNode *)(*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, overlays))), 1);
                    (*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, overlays))) = 0;
                    variant = (*(s16 *)(character_cursor + offsetof(ResultState, variants)));
                    if (variant == 3) {
                        collect_render_node_graph((CollectRenderNode *)(*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, main_nodes))), 1);
                        (*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, main_nodes))) = 0;
                        (*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, main_nodes))) = build_render_node_from_source(assets->assets->sources[(scale & 1) + 0x78], 0.0f);
                    } else {
                        s32 first_overlay = (scale & 1) * 3 + 0x7C;
                        s32 source_index = variant + first_overlay;
                        (*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, overlays))) = build_render_node_from_source(assets->assets->sources[source_index], 0.0f);
                        set_render_record_value((Node *)(*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, main_nodes))), 1, 0.0f);
                        update_render_animation_node((RenderRecordNode *)(*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, main_nodes))));
                    }
                }
            } else {
                RenderNode *overlay;
                advance_render_animation_node((RenderRecordNode *)(*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, main_nodes))), 1.0f);
                overlay = (*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, overlays)));
                if (overlay != 0)
                    advance_render_animation_node((RenderRecordNode *)overlay, 1.0f);
            }
            {
                RenderNode *tail = (*(RenderNode **)(nodes_cursor + offsetof(ResultRenderState, tail_nodes)));
                if (tail != 0)
                    advance_render_animation_node((RenderRecordNode *)tail, 1.0f);
            }
            ++side;
            character_cursor += sizeof(s16);
            clock_cursor += sizeof(f32);
            nodes_cursor += sizeof(RenderNode *);
        } while (side < 2);
    }

    if (state->time < state->duration)
        return;
    state->phase = 2;
    state->time = 0.0f;
    task->step = FUN_002570a0 == 0 ? 0 : FUN_002570a0;
    render_task = state->render_task;
    render_task->step = FUN_00256bf0 == 0 ? 0 : FUN_00256bf0;

    {
        side = 0;
        do {
            RenderNode *overlay;
            state->side_times[side] = 0.0f;
            scale = find_character_animation_scale_key_index(state->characters[side]);
            overlay = nodes->overlays[side];
            if (overlay != 0) {
                collect_render_node_graph((CollectRenderNode *)overlay, 1);
                collect_render_node_graph((CollectRenderNode *)nodes->main_nodes[side], 1);
                nodes->overlays[side] = 0;
                nodes->main_nodes[side] = 0;
                nodes->main_nodes[side] = build_render_node_from_source(assets->assets->sources[(scale & 1) + 0x78], 0.0f);
            }
            set_render_record_value((Node *)nodes->transitions[side], 1, 0.0f);
            update_render_animation_node((RenderRecordNode *)nodes->transitions[side]);
            ++side;
        } while (side < 2);
    }

    if (!(state->side_values[0] < state->side_values[1])) {
        scale = find_character_animation_scale_key_index(state->characters[0]);
        nodes->final_node = build_render_node_from_source(assets->assets->sources[(scale & 1) + 0x74], 0.0f);
    } else {
        scale = find_character_animation_scale_key_index(state->characters[1]);
        nodes->final_node = build_render_node_from_source(assets->assets->sources[(scale & 1) + 0x76], 0.0f);
    }
    set_render_record_value((Node *)nodes->banner, 1, 240.0f);
    update_render_animation_node((RenderRecordNode *)nodes->banner);
}
