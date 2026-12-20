#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;
typedef void (*MenuCallback)(void);
typedef struct {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x278];
    RenderRecordNode *marker;
    u8 pad28C[0xD4];
    MenuCallback render;
    u8 pad364[0x18];
    s32 selection;
    u8 pad380[0x18];
    f32 frame;
} SceneState;

extern SceneState *D_00470934;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern s8 D_004703F4;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void FUN_002d4260(void);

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

void FUN_002d4340(void)
{
    SceneState *scene = D_00470934;
    f32 position[4];
    f32 color[4];
    SceneState *context;
    f32 step;
    f32 next;

    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    color[3] = scene->frame / 10.0f;
    {
        f32 *vector = position;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(vector)
        }
    }
    context = D_00470934;
    position[1] = 40.0f * (f32)scene->selection;
    render_node(context, scene->marker, position, color);

    step = D_004703F4 != 3 ? 1.0f : 1.2f;
    next = scene->frame + step;
    scene->frame = next;
    if (!(next < 10.0f)) {
        scene->frame = 0.0f;
        scene->render = FUN_002d4260;
    }
}
