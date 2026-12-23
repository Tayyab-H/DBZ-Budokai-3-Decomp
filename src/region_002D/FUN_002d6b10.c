#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;

typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef union {
    u128 alignment;
    struct { f32 x, y, z, w; } rgba;
    u8 bytes[16];
} SceneVector;

typedef struct {
    u8 pad000[0xC];
    u8 *resource;
    u8 pad010[0xB4];
    RenderRecordNode *node_c4;
    u8 pad0c8[4];
    RenderRecordNode *node_cc;
    u8 pad0d0[0x18C];
    RenderRecordNode *node_25c;
    RenderRecordNode *node_260;
    u8 pad264[0x118];
    s32 selection;
    s32 mode;
    u8 pad384[4];
    f32 timer;
    u8 pad38c[0x24];
    SceneVector vector_3b0;
    SceneVector vector_3c0;
} SceneState;

typedef char SceneVectorOffsets[
    (sizeof(SceneVector) == 16 &&
     offsetof(SceneState, node_c4) == 0xC4 && offsetof(SceneState, node_cc) == 0xCC &&
     offsetof(SceneState, node_25c) == 0x25C && offsetof(SceneState, node_260) == 0x260 &&
     offsetof(SceneState, selection) == 0x37C && offsetof(SceneState, mode) == 0x380 &&
     offsetof(SceneState, timer) == 0x388 &&
     offsetof(SceneState, vector_3b0) == 0x3B0 && offsetof(SceneState, vector_3c0) == 0x3C0) ? 1 : -1];

extern SceneState *D_00470934;
extern s8 D_004703F4;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void FUN_002d66b0(const u8 *, const u8 *, const u8 *);
extern void FUN_002d6400(const u8 *, const u8 *);

static inline void restore_color(RenderRecordNode *node, const u8 *color)
{
    if (color != 0) {
        const u8 *source = color;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

static inline void render_node(RenderRecordNode *node, const f32 *position, const u8 *color)
{
    SceneState *context = D_00470934;
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    resource = context->resource;
    D_00470704 = resource;
    D_00470708 = 0;
    D_0047070C = 0;
    set_resource_translation_context(resource, 0);
    D_00470238 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    restore_color(node, color);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

static inline void copy_vector(SceneVector *to, const SceneVector *from)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        sqc2 vf1, 0(to)
    }
}

void FUN_002d6b10(void)
{
    SceneVector second, warm, white, first;
    SceneState *scene = D_00470934;
    f32 speed, elapsed, blend;
    s32 selection;

    if (D_004703F4 != 3)
        speed = 1.0f;
    else
        speed = 1.2f;

    scene->timer += speed;
    blend = 0.0f;
    if (!(scene->timer < 50.0f)) {
        if (!(scene->timer < 70.0f))
            blend = 1.0f;
        else
            blend = (scene->timer - 50.0f) / 20.0f;
    }
    if (blend <= 0.0f)
        blend = 0.0f;

    white.rgba.x = 1.0f;
    white.rgba.y = 1.0f;
    white.rgba.z = 1.0f;
    white.rgba.w = 1.0f;
    white.rgba.w = blend;
    warm.rgba.x = 0.39f;
    warm.rgba.w = 1.0f;
    warm.rgba.y = 0.47f;
    warm.rgba.z = 0.2f;
    warm.rgba.w = blend;

    if (scene->mode == 0) {
        render_node(scene->node_c4, 0, white.bytes);
        render_node(scene->node_260, 0, white.bytes);
    } else {
        render_node(scene->node_25c, 0, white.bytes);
        render_node(scene->node_cc, 0, white.bytes);
    }

    copy_vector(&warm, &scene->vector_3c0);
    copy_vector(&first, &scene->vector_3c0);
    copy_vector(&second, &scene->vector_3b0);
    first.rgba.w = 0.0f;
    warm.rgba.w = blend;
    second.rgba.w = blend;

    selection = scene->selection;
    if (selection == 2) goto case_two;
    if (selection == 1) goto case_one;
    switch (selection) { case 0: goto case_zero; default: goto done; }
case_zero:
    FUN_002d66b0(first.bytes, first.bytes, first.bytes);
    FUN_002d6400(warm.bytes, warm.bytes);
    goto done;
case_one:
    FUN_002d66b0(first.bytes, 0, first.bytes);
    FUN_002d6400(second.bytes, warm.bytes);
    goto done;
case_two:
    FUN_002d66b0(first.bytes, first.bytes, 0);
    FUN_002d6400(warm.bytes, second.bytes);
done:
    ;
}