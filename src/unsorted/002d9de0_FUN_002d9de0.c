#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;
typedef void (*MenuCallback)(void);
typedef struct SceneState {
    u8 pad00[0xC];
    u8 *resource;
    RenderRecordNode *marker;
    u8 pad14[0x20];
    RenderRecordNode *moving;
    u8 pad38[0x22C];
    RenderRecordNode *hidden;
    u8 pad268[0xE4];
    MenuCallback animate;
    u8 pad350[0x40];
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
extern void set_render_record_value(RenderRecordNode *, s32, f32);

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

void FUN_002d9de0(void)
{
    SceneState *scene = D_00470934;
    f32 position[4];
    f32 *vector = position;
    f32 step;
    f32 next;

    /* VU0 macro code */
    asm volatile {
        sqc2 vf0, 0(vector)
    }
    position[1] = (167.0f * scene->frame) / 25.0f;
    position[0] = (-52.0f * scene->frame) / 25.0f;
    render_node(scene->moving, position, 0);

    set_render_record_value(scene->marker, 1, 35.0f);
    step = D_004703F4 != 3 ? 1.0f : 1.2f;
    next = scene->frame + step;
    scene->frame = next;
    if (!(next < 25.0f)) {
        scene->frame = 0.0f;
        scene->animate = 0;
        set_render_record_value(scene->marker, 1, 300.0f);
        set_render_record_value(scene->hidden, 1, 0.0f);
    }
}
