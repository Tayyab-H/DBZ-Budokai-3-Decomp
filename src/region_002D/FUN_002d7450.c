#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;
typedef union {
    u128 align;
    f32 f[4];
} Color;

typedef struct {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x9C];
    RenderRecordNode *node_ac;
    RenderRecordNode *node_b0;
    u8 padb4[0x290];
    void (*update)(void);
    u8 pad348[0x5C];
    f32 timer;
    u8 pad3a8[0x18];
    Color color;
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
extern void FUN_002dcc50(void);
extern void FUN_002dd180(void);
extern void FUN_002ddca0(void);
extern void FUN_002ddf00(void);
extern void FUN_002defe0(void);

static inline void copy_color(Color *destination, const Color *source)
{
    Color *to = destination;
    const Color *from = source;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        sqc2 vf1, 0(to)
    }
}

static inline void restore_color(RenderRecordNode *node, const f32 *color)
{
    if (color != 0) {
        const f32 *source = color;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

static inline void render_node(SceneState *state, RenderRecordNode *node, const f32 *position, const f32 *color)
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
    restore_color(node, color);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

void FUN_002d7450(void)
{
    SceneState *scene = D_00470934;
    void (*update)(void) = scene->update;
    Color color;

    if (update == FUN_002ddf00 || update == 0 || update == FUN_002defe0) {
        copy_color(&color, &scene->color);
        color.f[3] = 1.0f;
    } else if (update == FUN_002ddca0 || update == FUN_002dd180) {
        copy_color(&color, &scene->color);
        color.f[3] = 1.0f - scene->timer / 25.0f;
        if (color.f[3] <= 0.0f)
            color.f[3] = 0.0f;
    } else if (update == FUN_002dcc50) {
        copy_color(&color, &scene->color);
        color.f[3] = (scene->timer - 60.0f) / 25.0f;
        if (!(color.f[3] < 1.0f)) {
            color.f[3] = 1.0f;
            scene->update = FUN_002ddf00;
        }
        if (color.f[3] < 0.0f)
            color.f[3] = 0.0f;
    }
    render_node(D_00470934, scene->node_ac, 0, color.f);
    {
        RenderRecordNode *node = scene->node_b0;
        SceneState *context = D_00470934;
        render_node(context, node, 0, 0);
    }
}
