#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef void (*MenuDraw)(void);
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;
typedef struct MenuScene {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x28];
    RenderRecordNode *node_38;
    RenderRecordNode *node_3c;
    RenderRecordNode *node_40;
    RenderRecordNode *node_44;
    RenderRecordNode *node_48;
    RenderRecordNode *node_4c;
    RenderRecordNode *node_50;
    RenderRecordNode *node_54;
    u8 pad58[0x2E4];
    void *cursor;
    u8 pad340[0xC];
    MenuDraw redraw;
    u8 pad350[4];
    MenuDraw animation;
    u8 pad358[0x34];
    f32 elapsed;
} MenuScene;
typedef struct SavedDisplay {
    u8 pad00[0x1C];
    s16 render_word;
} SavedDisplay;

extern MenuScene *D_00470934;
extern SavedDisplay D_004E05DC;
extern s8 D_004703F4;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void set_render_runtime_word_00470714(s32);
extern void flush_render_queue_records(void);
extern void FUN_002d9770(f32 *, f32);
extern void FUN_002c0470(u32, s32);
extern void FUN_002c0490(void *, s64);

static inline void restore_color(RenderRecordNode *node, const f32 *color)
{
    if (color != 0) {
        const f32 *source = color;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

static inline void render_node(RenderRecordNode *node, const f32 *position, const f32 *color)
{
    MenuScene *state = D_00470934;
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
    restore_color(node, color);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}

static inline s16 saved_render_word(SavedDisplay *settings)
{
    return settings->render_word;
}

void FUN_002dea00(void)
{
    f32 slide[4], position[4];
    MenuScene *scene = D_00470934;
    MenuScene *timing;
    MenuDraw redraw;
    f32 opacity, delta;
    SavedDisplay *settings;
    SavedDisplay *saved_base;
    settings = (saved_base = &D_004E05DC);
    set_render_runtime_word_00470714(saved_render_word(settings));
    render_node(scene->node_48, 0, 0);
    render_node(scene->node_38, 0, 0);
    render_node(scene->node_3c, 0, 0);
    render_node(scene->node_40, 0, 0);
    render_node(scene->node_44, 0, 0);
    render_node(scene->node_54, 0, 0);
    render_node(scene->node_4c, 0, 0);
    render_node(scene->node_50, 0, 0);

    timing = D_00470934;
    {
        f32 *destination = slide;
        /* VU0 macro code */
        asm {
            sqc2 vf0, 0(destination)
        }
    }
    if (!(timing->elapsed < 7.0f))
        slide[0] = (-380.0f * (timing->elapsed - 7.0f)) / 23.0f;
    if (timing->elapsed < 18.0f)
        opacity = 1.0f - timing->elapsed / 18.0f;
    else
        opacity = 0.0f;
    FUN_002d9770(slide, opacity);
    if (D_004703F4 != 3)
        delta = 1.0f;
    else
        delta = 1.2f;
    timing->elapsed += delta;
    if (!(timing->elapsed < 30.0f))
        timing->animation = 0;

    redraw = scene->redraw;
    if (redraw != 0)
        redraw();

    scene = D_00470934;
    position[2] = 0.0f;
    position[0] = 415.0f;
    position[1] = 380.0f;
    position[3] = 1.0f;
    FUN_002c0470((u32)scene->cursor, (s32)position);
    FUN_002c0490(scene->cursor, -1);
    flush_render_queue_records();
}
