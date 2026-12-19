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

typedef struct TaskRecord TaskRecord;
typedef struct { f32 x, y, z, w; } RenderStateVector;
typedef struct { unsigned __int128 b, c; } RenderStatePair;
typedef struct { RenderStateVector a; RenderStatePair pair; RenderStateVector d, e; } RenderStateRecord;
void retire_tcb_record(TaskRecord *);
void push_render_state_record(const RenderStateRecord *);
void pop_render_state_record(void);

void FUN_002570a0(tcb_record *record)
{
    ResultTask *task = (ResultTask *)record;
    ResultAssetContext *assets = D_0046FDFC;
    ResultState *state = &task->state;
    ResultRenderState *nodes = &state->render_task->nodes;
    s32 paused;
    s32 side;
    u8 *node_cursor;
    u8 *character;
    RenderNode *node;
    RenderSearchNode *found;
    u8 *base;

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

    side = 0;
    node_cursor = (u8 *)nodes;
    do {
        node = *(RenderNode **)(node_cursor + 0xC);
        if (node != 0)
            advance_render_animation_node((RenderRecordNode *)node, 1.0f);
        node = *(RenderNode **)(node_cursor + 0x2C);
        if (node != 0)
            advance_render_animation_node((RenderRecordNode *)node, 1.0f);
        ++side;
        node_cursor += 4;
    } while (side < 2);

    node = nodes->final_node;
    if (node != 0)
        advance_render_animation_node((RenderRecordNode *)node, 1.0f);

    if (state->phase == 3) {
        push_render_state_record(0);
        set_render_record_value((Node *)nodes->primary, 1, state->time);
        update_render_animation_node((RenderRecordNode *)nodes->primary);
        pop_render_state_record();

        side = 0;
        character = (u8 *)state;
        do {
            if (find_character_animation_scale_key_index(*(s16 *)(character + 0x34)) & 1)
                found = FUN_00259cc0((RenderSearchNode *)nodes->primary, 0xF);
            else
                found = FUN_00259cc0((RenderSearchNode *)nodes->primary, 0xE);
            if (found != 0)
                FUN_002544a0(((ResultRenderEntry *)found)->payload, *(s16 *)(character + 0x34));
            ++side;
            character += 2;
        } while (side < 2);
    }

    if (state->phase == 2) {
        if (state->time < 90.0f)
            return;

        state->phase = 3;
        state->time = 0.0f;
        node = nodes->primary;
        if (node != 0)
            collect_render_node_graph((CollectRenderNode *)node, 1);
        nodes->primary = 0;

        node = nodes->final_node;
        if (node != 0)
            collect_render_node_graph((CollectRenderNode *)node, 1);
        nodes->final_node = 0;

        base = assets->translation_base;
        D_00470704 = base;
        D_0047070C = 0x04000000;
        D_00470708 = 0;
        set_resource_translation_context(base, 0x04000000);
        D_00470238 = 0;

        push_render_state_record(0);
        nodes->primary = build_render_node_from_source(assets->assets->sources[0x7A], 0.0f);
        set_render_record_value((Node *)nodes->primary, 1, 0.0f);
        update_render_animation_node((RenderRecordNode *)nodes->primary);
        pop_render_state_record();

        side = 0;
        character = (u8 *)state;
        do {
            if (find_character_animation_scale_key_index(*(s16 *)(character + 0x34)) & 1)
                found = FUN_00259cc0((RenderSearchNode *)nodes->primary, 0xF);
            else
                found = FUN_00259cc0((RenderSearchNode *)nodes->primary, 0xE);
            if (found != 0)
                FUN_002544a0(((ResultRenderEntry *)found)->payload, *(s16 *)(character + 0x34));
            ++side;
            character += 2;
        } while (side < 2);

        side = 0;
        node_cursor = (u8 *)nodes;
        do {
            node = *(RenderNode **)(node_cursor + 0xC);
            if (node != 0)
                collect_render_node_graph((CollectRenderNode *)node, 1);
            ++side;
            *(RenderNode **)(node_cursor + 0xC) = 0;
            node_cursor += 4;
        } while (side < 2);
    } else if (!(state->time < 30.0f)) {
        retire_tcb_record((TaskRecord *)task);
    }
}
