#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;
typedef struct {
    u8 pad00[0xc];
    u8 *resource;
    u8 pad10[0x84];
    RenderRecordNode *unselected;
    RenderRecordNode *selected;
    u8 pad9c[0x2e0];
    s32 selection;
    u8 pad380[0x50];
    const s16 *positions[3];
    s32 limits[3];
} SceneState;
typedef struct {
    f32 xyz[3];
} SceneOffsets;

extern SceneState *D_00470934;
extern const SceneOffsets D_00456BC8;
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
        asm {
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

void FUN_002d7dc0(void)
{
    SceneOffsets offsets;
    SceneState *scene = D_00470934;
    s32 selection;
    f32 position[4];
    offsets = D_00456BC8;
    selection = scene->selection;
    if (selection != 3) {
        f32 *vector = position;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(vector)
        }
        position[1] = 40.0f * (f32)selection;
        if ((s16)*scene->positions[selection] != (s32)((u32)scene->limits[selection] - 1u))
            render_node(scene->selected, position, 0);
        position[0] = offsets.xyz[selection];
        if (*scene->positions[selection] != 0)
            render_node(scene->unselected, position, 0);
    }
}
