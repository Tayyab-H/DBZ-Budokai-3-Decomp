#include "m2c_prelude.h"

extern void collect_render_queue_records(u8 *node);
extern void pop_render_state_record(void);
typedef struct RenderStateRecord RenderStateRecord;
extern void push_render_state_record(const RenderStateRecord *record);
extern void set_resource_translation_context(u8 *resource, s32 limit);
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
typedef struct AnimationContext AnimationContext;
typedef struct SceneQueuedRecord {
    u8 unknown_00[0x50];
    f32 position[4];
} SceneQueuedRecord;
typedef struct RenderRecordNode {
    AnimationContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
    u8 unknown_14[0x14];
    struct RenderRecordNode *link_28;
    struct RenderRecordNode *link_2C;
    SceneQueuedRecord *queued;
} RenderRecordNode;
extern void advance_render_animation_node(RenderRecordNode *node, f32 delta);
typedef struct {
    u8 unknown_00[0xC];
    u8 *resource_context;
    u8 unknown_10[0x64];
    RenderRecordNode *primary[4];
    RenderRecordNode *alternate[3];
} SceneRenderOwner;
extern SceneRenderOwner *D_00470934;
extern void apply_render_position_vector(const f32 *vector);

static inline void begin_scene_record(const f32 *position, SceneRenderOwner *owner, RenderRecordNode *node, const f32 *vector)
{
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    resource = owner->resource_context;
    D_00470704 = resource;
    D_00470708 = 0;
    D_0047070C = 0;
    set_resource_translation_context(resource, 0);
    D_00470238 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (vector != 0) {
        u8 *position_destination = (u8 *)node->queued->position;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(vector)
            sqc2 vf1, 0(position_destination)
        }
    }
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

#define DRAW_SCENE_PAIR(scene, slot, vector) do { \
    RenderRecordNode *pair_node = (scene)->primary[(slot)]; \
    SceneRenderOwner *pair_resources = D_00470934; \
    begin_scene_record(0, pair_resources, pair_node, (vector)); \
    pair_node = (scene)->alternate[(slot)]; \
    pair_resources = D_00470934; \
    begin_scene_record(0, pair_resources, pair_node, (vector)); \
} while (0)

void FUN_002d80a0(const u8 *first, const u8 *second, const u8 *third, const u8 *fourth) {
    const f32 *arg0 = (const f32 *)first;
    const f32 *arg1 = (const f32 *)second;
    const f32 *arg2 = (const f32 *)third;
    const f32 *arg3 = (const f32 *)fourth;
    SceneRenderOwner *temp_s0_7;
    void *active;

    active = D_00470934;
    {
        RenderRecordNode *pair_node = ((SceneRenderOwner *)active)->primary[0];
        SceneRenderOwner *pair_resources;
        begin_scene_record(0, (SceneRenderOwner *)active, pair_node, arg0);
        pair_node = ((SceneRenderOwner *)active)->alternate[0];
        pair_resources = D_00470934;
        begin_scene_record(0, pair_resources, pair_node, arg0);
    }
    DRAW_SCENE_PAIR((SceneRenderOwner *)active, 1, arg1);
    DRAW_SCENE_PAIR((SceneRenderOwner *)active, 2, arg2);
    active = ((SceneRenderOwner *)active)->primary[3];
    temp_s0_7 = D_00470934;
    begin_scene_record(0, temp_s0_7, (RenderRecordNode *)active, arg3);
}
