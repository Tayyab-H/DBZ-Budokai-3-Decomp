/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2D8D00.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Reconstructed retail callback, animation, and render state handling. */
#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef union RenderColor {
    u128 align;
    f32 rgba[4];
} RenderColor;

typedef void (*SceneCallback)(void);
typedef struct SceneState {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x5C];
    RenderRecordNode *node;
    u8 pad70[0x2D4];
    SceneCallback callback;
    u8 pad348[0x30];
    s32 mode;
    u8 pad37c[0x28];
    f32 frame;
    u8 pad3a8[8];
    RenderColor base_color;
    RenderColor transition_color;
} SceneState;

extern SceneState *D_00470934;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void FUN_002ddf00(void);
extern void FUN_002defe0(void);
extern void FUN_002ddca0(void);
extern void FUN_002dd180(void);
extern void FUN_002dcc50(void);
extern void FUN_002de250(void);

static inline void copy_color(RenderColor *dst, const RenderColor *src)
{
    RenderColor *destination = dst;
    const RenderColor *source = src;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(destination)
    }
}

static inline void restore_position(RenderRecordNode *node, const u8 *restore)
{
    if (restore != 0) {
        const u8 *source = restore;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

static inline void render_node(SceneState *state, RenderRecordNode *node, const f32 *position, const u8 *restore)
{
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    resource = state->resource;
    D_00470704 = resource;
    D_00470708 = 0;
    D_0047070C = 0;
    set_resource_translation_context(resource, 0);
    D_00470238 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    restore_position(node, restore);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

void FUN_002d8d00(void)
{
    RenderColor color;
    SceneState *scene = D_00470934;
    SceneCallback callback;

    if (scene->mode == 5)
        return;
    callback = scene->callback;
    if (callback == 0)
        return;

    if (callback == FUN_002ddf00 || callback == FUN_002defe0) {
        RenderRecordNode *node;
        SceneState *context;
        copy_color(&color, &scene->transition_color);
        color.rgba[3] = 1.0f;
        node = scene->node;
        context = D_00470934;
        render_node(context, node, 0, (const u8 *)&color);
    } else if (callback == FUN_002ddca0 || callback == FUN_002dd180) {
        RenderRecordNode *node;
        SceneState *context;
        copy_color(&color, &scene->transition_color);
        color.rgba[3] = 1.0f - scene->frame / 25.0f;
        if (color.rgba[3] <= 0.0f)
            return;
        node = scene->node;
        context = D_00470934;
        render_node(context, node, 0, (const u8 *)&color);
    } else if (callback == FUN_002dcc50) {
        RenderRecordNode *node;
        SceneState *context;
        copy_color(&color, &scene->transition_color);
        color.rgba[3] = (scene->frame - 60.0f) / 25.0f;
        if (!(color.rgba[3] < 1.0f))
            color.rgba[3] = 1.0f;
        if (color.rgba[3] < 0.0f)
            return;
        node = scene->node;
        context = D_00470934;
        render_node(context, node, 0, (const u8 *)&color);
    } else if (callback == FUN_002de250) {
        RenderRecordNode *node;
        SceneState *context;
        copy_color(&color, &scene->transition_color);
        color.rgba[3] = (scene->frame - 25.0f) / 10.0f;
        if (!(color.rgba[3] < 1.0f))
            color.rgba[3] = 1.0f;
        if (color.rgba[3] < 0.0f)
            return;
        node = scene->node;
        context = D_00470934;
        render_node(context, node, 0, (const u8 *)&color);
    } else {
        render_node(scene, scene->node, 0, (const u8 *)&scene->base_color);
    }
}
