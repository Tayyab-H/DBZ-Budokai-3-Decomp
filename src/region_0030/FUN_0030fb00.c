#include "m2c_prelude.h"

typedef union {
    void (*exit_transition)(void *);
    void (*mode_transition)(u8 *);
} TransitionCallback;

typedef struct {
    s32 nodes[2];
    u8 reserved08[6];
    u8 phase;
    u8 selection;
    f32 countdown;
} TransitionRenderState;

typedef struct {
    u8 reserved00[0x1C];
    TransitionCallback callback;
    u8 reserved20[0x10];
    TransitionRenderState *state;
} TransitionTask;

typedef struct {
    u8 reserved00[0x14];
    s32 *transition_nodes;
    u8 reserved18[4];
    s32 *menu_nodes;
} TransitionNodeLists;

typedef struct {
    u8 reserved00[8];
    TransitionNodeLists *lists;
    u8 *resource_header;
} TransitionResources;

extern void FUN_00133b50(s32, s32);
extern s32 FUN_00143d60(s32, s32, s32, s32 *);
extern s32 FUN_00143f20(s32, s32, f32);
extern s32 acquire_render_record_node(s32, f32);
typedef struct RenderRecordNode RenderRecordNode;
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern s32 build_render_node_from_source(s32, f32);
typedef struct CollectRenderNode CollectRenderNode;
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern void collect_render_queue_records(u8 *);
extern void flush_render_queue_records(void);
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_0030f350(void *);
extern void FUN_0030f9c0(u8 *);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_0047099C;
extern u16 D_00492FCE[], D_00492FD2[], D_00493032[];
extern s8 D_004B4B63[];
extern f32 D_004E0614[];

#define BEGIN_RENDER_CONTEXT(resources) do { \
    u8 *header = (resources)->resource_header; \
    D_00470704 = (s32)header; \
    D_0047070C = 0x6000; \
    D_00470708 = 0; \
    set_resource_translation_context(header, 0x6000); \
    D_00470238 = 0; \
} while (0)

void FUN_0030fb00(u8 *arg)
{
    TransitionTask *task = (TransitionTask *)arg;
    TransitionRenderState *state = task->state;
    TransitionResources *resources;
    TransitionCallback callback;
    s32 offset = D_004B4B63[0] * 0xB8;
    u16 pressed = *(u16 *)((u8 *)D_00492FCE + offset);

    if (pressed & 0x4000) {
        f32 zero;
        if (state->selection == 1) {
            state->countdown = 20.0f;
            resources = (TransitionResources *)D_0047099C;
            BEGIN_RENDER_CONTEXT(resources);
            if (state->nodes[0])
                collect_render_node_graph((CollectRenderNode *)(u32)state->nodes[0], 1);
            zero = 0.0f;
            state->nodes[0] = build_render_node_from_source(resources->lists->transition_nodes[1], zero);
            if (state->nodes[1]) {
                collect_render_node_graph((CollectRenderNode *)(u32)state->nodes[1], 1);
                state->nodes[1] = 0;
            }
            callback.exit_transition = FUN_0030f350;
            task->callback.exit_transition = callback.exit_transition == 0 ? 0 : callback.exit_transition;
        } else {
            state->countdown = 20.0f;
            resources = (TransitionResources *)D_0047099C;
            BEGIN_RENDER_CONTEXT(resources);
            if (state->nodes[0])
                collect_render_node_graph((CollectRenderNode *)(u32)state->nodes[0], 1);
            zero = 0.0f;
            state->nodes[0] = build_render_node_from_source(resources->lists->transition_nodes[1], zero);
            if (state->nodes[1]) {
                collect_render_node_graph((CollectRenderNode *)(u32)state->nodes[1], 1);
                state->nodes[1] = 0;
            }
            callback.mode_transition = FUN_0030f9c0;
            task->callback.mode_transition = callback.mode_transition == 0 ? 0 : callback.mode_transition;
        }
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= zero))
            FUN_00143d60(0, 0, 0x16, 0);
    } else if (pressed & 0x1000) {
        state->countdown = 20.0f;
        resources = (TransitionResources *)D_0047099C;
        BEGIN_RENDER_CONTEXT(resources);
        if (state->nodes[0])
            collect_render_node_graph((CollectRenderNode *)(u32)state->nodes[0], 1);
        state->nodes[0] = build_render_node_from_source(resources->lists->transition_nodes[1], 0.0f);
        if (state->nodes[1]) {
            collect_render_node_graph((CollectRenderNode *)(u32)state->nodes[1], 1);
            state->nodes[1] = 0;
        }
        callback.exit_transition = FUN_0030f350;
        task->callback.exit_transition = callback.exit_transition == 0 ? 0 : callback.exit_transition;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 0x16, 0);
    } else if ((*(u16 *)((u8 *)D_00492FD2 + offset) | *(u16 *)((u8 *)D_00493032 + offset)) & 0x50) {
        if (state->selection)
            state->selection = 0;
        else
            state->selection = 1;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 2, 0);
        resources = (TransitionResources *)D_0047099C;
        BEGIN_RENDER_CONTEXT(resources);
        if (state->nodes[1])
            collect_render_node_graph((CollectRenderNode *)(u32)state->nodes[1], 1);
        state->nodes[1] = acquire_render_record_node(*(s32 *)((u8 *)resources->lists->menu_nodes + ((state->selection + 0xE) * 4)), 0.0f);
    }

    resources = (TransitionResources *)D_0047099C;
    flush_render_queue_records();
    FUN_00133b50(0, 0);
    BEGIN_RENDER_CONTEXT(resources);
    if (state->nodes[0]) {
        advance_render_animation_node((RenderRecordNode *)(u32)state->nodes[0], 1.0f);
        collect_render_queue_records((u8 *)(u32)state->nodes[0]);
    }
    if (state->nodes[1]) {
        advance_render_animation_node((RenderRecordNode *)(u32)state->nodes[1], 1.0f);
        collect_render_queue_records((u8 *)(u32)state->nodes[1]);
    }
}
