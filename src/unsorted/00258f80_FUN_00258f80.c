#include "m2c_prelude.h"

#include "preview_panel_task.h"
typedef struct {u8 unknown00[0x14]; void **sources;} ModelBank;
typedef struct {u8 unknown00[0xe60]; u8 *translation; u32 unknown_e64; ModelBank *bank;} SceneAssets;
typedef struct {u8 unknown00[0x88ec]; s32 paused;} BattleRuntime;

extern SceneAssets *D_0046FDFC;
extern BattleRuntime *D_00470570;
extern f32 D_00470710;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern s32 FUN_0021c460(s32);
extern void set_resource_translation_context(u8 *,s32);
typedef struct RenderStateRecord RenderStateRecord;
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
typedef struct RenderRecordNode RenderRecordNode;
extern void advance_render_animation_node(RenderRecordNode *, f32);
typedef struct CollectRenderNode CollectRenderNode;
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern PreviewNode *build_render_node_from_source(const void *, f32);
extern void FUN_00258e80(void *);

void FUN_00258f80(PreviewTask *task)
{
    SceneAssets *assets = D_0046FDFC;
    PreviewState *state = &task->data.preview;
    PreviewDrawingState *drawing = &state->drawing_task->data.drawing;
    s32 i;
    u8 *translation;
    FUN_0021c460(state->character);
    if ((D_00470570 ? D_00470570->paused : 0) != 0) return;
    state->frame += D_00470710;
    translation = assets->translation;
    D_00470704 = translation;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(translation, 0x04000000);
    D_00470238 = 0;
    push_render_state_record(0);

    i = 0;
    do {
        f32 u_min, u_max;
        advance_render_animation_node((RenderRecordNode *)drawing->items[i], 1.0f);
        u_min = 128.5f;
        u_max = 159.5f;
        switch (state->style[i] & 0xF) {
        case 1: u_min = 0.5f; u_max = 31.5f; break;
        case 2: u_min = 32.5f; u_max = 63.5f; break;
        case 8: u_min = 64.5f; u_max = 95.5f; break;
        case 4: u_min = 96.5f; u_max = 127.5f; break;
        }
        if (drawing->items[i]) {
            drawing->items[i]->child->sprite->u_min = u_min;
            drawing->items[i]->child->sprite->u_max = u_max;
        }
        ++i;
    } while (i < 5);
    if (drawing->screen) {
        advance_render_animation_node((RenderRecordNode *)drawing->screen, 1.0f);
    }
    pop_render_state_record();
    if (!(state->frame < 60.0f)) {
        state->phase = 3;
        state->frame = 0.0f;
        task->callback = FUN_00258e80 == 0 ? 0 : (void (*)(PreviewTask *))FUN_00258e80;
        if (drawing->screen) {
            collect_render_node_graph((CollectRenderNode *)drawing->screen, 1);
        }
        drawing->screen = 0;
        drawing->screen = build_render_node_from_source(assets->bank->sources[5], 0.0f);
    }
}
