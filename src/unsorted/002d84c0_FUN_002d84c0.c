#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef void (*SceneCallback)(void);
typedef struct SceneState {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x60];
    RenderRecordNode *node_at_70;
    u8 pad74[0x2D0];
    SceneCallback scene_callback;
    u8 pad348[0x18];
    SceneCallback draw_callback;
    u8 pad364[0x18];
    s32 selection;
    u8 pad380[0x30];
    u8 vector_3b0[16];
    u8 vector_3c0[16];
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

extern void FUN_002ddf00(void);
extern void FUN_002defe0(void);
extern void FUN_002de250(void);
extern void FUN_002d7fc0(void);
extern void FUN_002d80a0(const u8 *first, const u8 *second, const u8 *third, const u8 *fourth);

void FUN_002d84c0(void)
{
    SceneState *scene = D_00470934;
    SceneCallback callback = scene->scene_callback;
    if (callback == FUN_002ddf00 || callback == 0 || callback == FUN_002de250 || callback == FUN_002defe0) {
        RenderRecordNode *node = scene->node_at_70;
        SceneState *context = D_00470934;
        render_node(context, node, 0, scene->vector_3c0);
    } else {
        render_node(scene, scene->node_at_70, 0, scene->vector_3b0);
    }
    if (scene->draw_callback == FUN_002d7fc0) {
        switch (scene->selection) {
        case 0:
            FUN_002d80a0(scene->vector_3b0, scene->vector_3c0, scene->vector_3c0, scene->vector_3c0);
            break;
        case 1:
            FUN_002d80a0(scene->vector_3c0, scene->vector_3b0, scene->vector_3c0, scene->vector_3c0);
            break;
        case 2:
            FUN_002d80a0(scene->vector_3c0, scene->vector_3c0, scene->vector_3b0, scene->vector_3c0);
            break;
        default:
            FUN_002d80a0(scene->vector_3c0, scene->vector_3c0, scene->vector_3c0, scene->vector_3b0);
            break;
        }
    } else {
        const u8 *all = scene->vector_3c0;
        FUN_002d80a0(all, all, all, all);
    }
}
