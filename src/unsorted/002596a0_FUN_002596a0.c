#include "m2c_prelude.h"

#include "preview_panel_task.h"

typedef struct { u8 pad00[0x14]; void **sources; } PreviewBank;
typedef struct {
    u8 pad000[0xE60];
    u8 *header;
    u8 padE64[4];
    PreviewBank *bank;
} PreviewAssets;
typedef struct { u8 pad0000[0x88EC]; s32 paused; } PreviewGame;
extern PreviewGame *D_00470570;
extern PreviewAssets *D_0046FDFC;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern f32 D_00470710;
extern void set_resource_translation_context(u8 *, s32);
typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct Node Node;
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void update_render_animation_node(RenderRecordNode *);
extern s32 find_character_animation_scale_key_index(s32);
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern PreviewNode *build_render_node_from_source(void *, f32);

#define ACTIVATE_ASSETS(assets) do {     u8 *header = (assets)->header;     D_00470704 = header;     D_0047070C = 0x04000000;     D_00470708 = 0;     set_resource_translation_context(header, 0x04000000);     D_00470238 = 0; } while (0)


extern s32 FUN_0021c460(s32);

void FUN_002596a0(PreviewTask *task)
{
    PreviewAssets *assets = D_0046FDFC;
    PreviewState *state = &task->data.preview;
    PreviewDrawingState *drawing = &state->drawing_task->data.drawing;
    s32 i;

    FUN_0021c460(state->character);
    if (D_00470570 != 0 ? D_00470570->paused : 0)
        return;
    state->frame += D_00470710;
    ACTIVATE_ASSETS(assets);
    if (state->duration - state->frame <= 30.0f) {
        advance_render_animation_node((RenderRecordNode *)drawing->screen, 1.0f);
        FUN_00258d40(state, 0x44);
    }

    if (state->frame < state->duration)
        return;
    state->phase = 1;
    state->frame = 0.0f;
    task->callback = FUN_002591e0 == 0 ? 0 : FUN_002591e0;
    if (drawing->screen)
        collect_render_node_graph((CollectRenderNode *)drawing->screen, 1);
    drawing->screen = 0;
    drawing->screen = build_render_node_from_source(assets->bank->sources[3], 0.0f);
    drawing->caption = build_render_node_from_source(assets->bank->sources[17], 0.0f);

    i = 0;
    do {
        f32 u_min, u_max;
        drawing->items[i] = build_render_node_from_source(assets->bank->sources[10 + i], 0.0f);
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
}

