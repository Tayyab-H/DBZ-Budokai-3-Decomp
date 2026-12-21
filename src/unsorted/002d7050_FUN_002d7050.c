#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef struct {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x25C];
    RenderRecordNode *nodes[2];
    u8 pad274[0x108];
    s32 selection;
} SceneState;
typedef struct {
    s32 x[3];
    s32 y[3];
} SceneCoordinates;
extern const SceneCoordinates D_00456BE0;

extern SceneState *D_00470934;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);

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

void FUN_002d7050(void)
{
    f32 position[2][4];
    SceneCoordinates coords;
    SceneState *scene;
    s32 i;

    scene = D_00470934;
    coords = D_00456BE0;
    position[0][0] = (f32)coords.x[scene->selection];
    position[0][1] = (f32)coords.y[scene->selection];
    position[0][2] = 0.0f;
    position[0][3] = 1.0f;
    position[1][0] = 193.0f;
    position[1][1] = (f32)coords.y[scene->selection];
    position[1][2] = 0.0f;
    position[1][3] = 1.0f;
    for (i = 0; i < 2; ++i) {
        RenderRecordNode *node = scene->nodes[i];
        SceneState *ctx = D_00470934;
        render_node(ctx, node, position[i], 0);
    }
}
