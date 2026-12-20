#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;
typedef struct SceneState {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0xE4];
    RenderRecordNode *base_left;
    RenderRecordNode *base_right;
    u8 padfc[0x284];
    s32 selection;
} SceneState;

extern s8 D_004B4B40[];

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

void FUN_002d6400(const u8 *left, const u8 *right)
{
    SceneState *scene = D_00470934;
    const s8 *selection = D_004B4B40 + scene->selection * 10 + 0x2BA86;
    s32 option_left = selection[0];
    s32 option_right = selection[1];

    render_node(((RenderRecordNode **)((u8 *)scene + 0xFC))[option_left], 0, left);
    render_node(scene->base_left, 0, left);
    render_node(((RenderRecordNode **)((u8 *)scene + 0x108))[option_right], 0, right);
    render_node(scene->base_right, 0, right);
}
