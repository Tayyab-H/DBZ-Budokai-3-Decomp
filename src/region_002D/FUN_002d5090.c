#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef struct SceneState {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x29C];
    RenderRecordNode *node_2ac;
    RenderRecordNode *node_2b0;
    RenderRecordNode *node_2b4;
    RenderRecordNode *node_2b8;
    RenderRecordNode *node_2bc;
    RenderRecordNode *node_2c0;
    RenderRecordNode *node_2c4;
} SceneState;

typedef char SceneStateOffsets[
    (offsetof(SceneState, resource) == 0xC &&
     offsetof(SceneState, node_2ac) == 0x2AC &&
     offsetof(SceneState, node_2c4) == 0x2C4) ? 1 : -1];

extern u16 D_00492FCC[], D_00493084[];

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


typedef struct SceneVector {
    f32 x, y, z, w;
} SceneVector;

typedef struct SceneDisplaySettings {
    u8 pad00[0x1C];
    s16 index;
    u8 pad1e[6];
    s32 x, y;
} SceneDisplaySettings;

extern SceneDisplaySettings D_004E05DC;

void FUN_002d5090(void)
{
    union { SceneVector xyz; u128 alignment; } position;
    SceneDisplaySettings *display = &D_004E05DC;
    SceneState *scene = D_00470934;
    SceneState *context;
    RenderRecordNode *node;
    u32 flags;

    position.xyz.x = (f32)display->x;
    flags = D_00492FCC[0] | D_00493084[0];
    position.xyz.y = (f32)display->y;
    position.xyz.w = 1.0f;
    position.xyz.z = 0.0f;
    if (flags & 0x2000) {
        render_node(scene, scene->node_2b0, &position.xyz.x, 0);
        return;
    }
    if (flags & 0x8000) {
        render_node(scene, scene->node_2b4, 0, 0);
        node = scene->node_2ac;
        scene = D_00470934;
        render_node(scene, node, 0, 0);
        return;
    }

    render_node(scene, scene->node_2ac, 0, 0);

    { RenderRecordNode *current_node = scene->node_2b8; SceneState *current_context = D_00470934; render_node(current_context, current_node, 0, 0); }
    { RenderRecordNode *current_node = scene->node_2bc; SceneState *current_context = D_00470934; render_node(current_context, current_node, 0, 0); }
    { RenderRecordNode *current_node = scene->node_2c0; SceneState *current_context = D_00470934; render_node(current_context, current_node, &position.xyz.x, 0); }
    { RenderRecordNode *current_node = scene->node_2c4; SceneState *current_context = D_00470934; render_node(current_context, current_node, &position.xyz.x, 0); }
}
