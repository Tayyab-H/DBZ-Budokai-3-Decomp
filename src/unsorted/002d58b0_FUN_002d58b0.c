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
    u8 pad10[0x27C];
    RenderRecordNode *background[2];
    RenderRecordNode *foreground[2];
    u8 pad29c[0xD4];
    SceneCallback fade_callback;
    u8 pad374[0x24];
    f32 counter;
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
extern s8 D_004703F4;

void FUN_002d58b0(void)
{
    SceneVector color, position;
    SceneDisplaySettings *display = &D_004E05DC;
    SceneState *scene = D_00470934;
    RenderRecordNode *node;
    SceneState *context;
    f32 step;

    position.x = (f32)display->x;
    position.y = (f32)display->y;
    position.z = 0.0f;
    position.w = 1.0f;
    step = (D_004703F4 != 3) ? 1.0f : 1.2f;
    scene->counter += step;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f;
    if (!(scene->counter < 30.0f)) {
        color.w = 0.0f;
        scene->fade_callback = 0;
    } else {
        color.w = 1.0f - scene->counter / 30.0f;
    }

    context = D_00470934;
    node = scene->background[display->index];
    render_node(context, node, 0, (const u8 *)&color);
    context = D_00470934;
    node = scene->foreground[display->index];
    render_node(context, node, &position.x, (const u8 *)&color);
}
