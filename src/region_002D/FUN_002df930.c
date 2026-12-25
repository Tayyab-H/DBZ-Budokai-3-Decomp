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
    u8 pad10[0x3C];
    RenderRecordNode *node_at_4c;
    RenderRecordNode *node_at_50;
    u8 pad54[0x210];
    RenderRecordNode *node_at_264;
    u8 pad268[0xDC];
    void (*draw_344)(void);
    void (*draw_348)(void);
    u8 pad34c[0x14];
    void (*draw_360)(void);
    u8 pad364[4];
    void (*draw_368)(void);
} SceneState;

extern SceneState *D_00470934;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(RenderRecordNode *);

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
    collect_render_queue_records(node);
    pop_render_state_record();
}


extern const u16 D_00492FCE[], D_00493086[];
extern u8 D_004E05DC[];
void set_render_runtime_word_00470714(s32);
void FUN_002b5fd0(s64 mode, s32 kind);
void FUN_002d6b10(void);
void FUN_002d6890(void);
void flush_render_queue_records(void);

#define DRAW(field) do { void (*draw)(void) = state->field; if (draw != 0) draw(); } while (0)

void FUN_002df930(void)
{
    u8 *settings = D_004E05DC;
    SceneState *state = D_00470934;
    if ((D_00492FCE[0] | D_00493086[0]) & 1u) {
        FUN_002b5fd0((s64)0x40001 << 32, 3);
        return;
    }
    set_render_runtime_word_00470714(*(const s16 *)(settings + 0x1C));
    {
        void (*draw)(void);
        draw = state->draw_344;
        if (draw != 0) draw();
    }
    DRAW(draw_360);
    DRAW(draw_348);
    DRAW(draw_368);
    render_node(D_00470934->node_at_264, 0, 0);
    FUN_002d6b10();
    FUN_002d6890();
    render_node(state->node_at_4c, 0, 0);
    render_node(state->node_at_50, 0, 0);
    flush_render_queue_records();
}
