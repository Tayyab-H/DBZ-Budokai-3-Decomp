#include "m2c_prelude.h"

typedef union {
    u128 aligned;
    struct { f32 red, green, blue, alpha; } channels;
} Tint;
typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {
    u8 pad00[0x30];
    u8 *position_record;
} NodeView;
typedef struct {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[8];
    RenderRecordNode *node[6];
    u8 pad30[0x348];
    s32 selected;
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

static inline void restore_tint(RenderRecordNode *node, const Tint *tint)
{
    if (tint != 0) {
        const Tint *source = tint;
        u8 *destination = ((NodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

void FUN_002d9770(f32 *position, f32 alpha)
{
    Tint tint;
    SceneState *scene;
    s32 i;
    RenderRecordNode *node;
    SceneState *translated;
    u8 *resource;

    i = 0;
    scene = D_00470934;
    for (; i < 6; ++i) {
        if (i != scene->selected) {
            f32 dim = 0.5f; f32 opaque = 1.0f;
            tint.channels.alpha = opaque; tint.channels.red = dim; tint.channels.green = dim; tint.channels.blue = dim;
        } else {
            tint.channels.red = 1.0f;
            tint.channels.green = 1.0f;
            tint.channels.blue = 1.0f;
            tint.channels.alpha = 1.0f;
        }
        tint.channels.alpha = alpha;
        node = scene->node[i];
        translated = D_00470934;
        push_render_state_record(0);
        push_render_state_record(0);
        if (position)
            apply_render_position_vector(position);
        resource = translated->resource;
        D_00470704 = resource;
        D_00470708 = 0;
        D_0047070C = 0;
        set_resource_translation_context(resource, 0);
        D_00470238 = 0;
        advance_render_animation_node(node, 1.0f);
        pop_render_state_record();
        restore_tint(node, &tint);
        collect_render_queue_records((u8 *)node);
        pop_render_state_record();
    }
}
