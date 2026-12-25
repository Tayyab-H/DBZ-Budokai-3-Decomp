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
    u8 pad10[0x29C];
    RenderRecordNode *node_2ac;
    u8 pad2b0[8];
    RenderRecordNode *node_2b8;
    RenderRecordNode *node_2bc;
    RenderRecordNode *node_2c0;
    RenderRecordNode *node_2c4;
    u8 pad2c8[0xAC];
    SceneCallback render_callback;
    u8 pad378[0x20];
    f32 transition_time;
    u8 pad39c[0x14];
    f32 first_restore[4];
    f32 second_restore[4];
} SceneState;

typedef struct {
    u8 pad00[0x24];
    s32 x, y;
} SceneDisplaySettings;

extern SceneDisplaySettings D_004E05DC;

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

static inline void render_node(RenderRecordNode *node, const f32 *position, const u8 *restore)
{
    SceneState *state = D_00470934;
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

void FUN_002d4cf0(void)
{
    f32 first_restore[4];
    f32 second_restore[4];
    f32 position[4];
    SceneDisplaySettings *display = &D_004E05DC;
    SceneState *scene = D_00470934;

    position[0] = (f32)display->x;
    position[1] = (f32)display->y;
    position[2] = 0.0f;
    position[3] = 1.0f;
    {
        f32 *out = first_restore;
        const f32 *source = scene->first_restore;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(out)
        }
    }
    {
        f32 *out = second_restore;
        const f32 *source = scene->second_restore;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(out)
        }
    }

    if (!(scene->transition_time < 15.0f)) {
        first_restore[3] = 0.0f;
        scene->render_callback = 0;
    } else {
        first_restore[3] = 1.0f - scene->transition_time / 15.0f;
    }
    second_restore[3] = first_restore[3];

    render_node(scene->node_2ac, 0, (const u8 *)first_restore);
    render_node(scene->node_2b8, 0, (const u8 *)first_restore);
    render_node(scene->node_2bc, 0, (const u8 *)first_restore);
    render_node(scene->node_2c0, position, (const u8 *)first_restore);
    render_node(scene->node_2c4, position, (const u8 *)first_restore);
}
