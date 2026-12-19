#include "results_panel_task.h"

typedef struct tcb_record tcb_record;
typedef struct ResultDrawer ResultDrawer;
struct ResultDrawer {
    PanelState *parent;
    RenderNode *primary;
    RenderNode *plate;
    RenderNode *left_panel;
    RenderNode *right_panel;
    RenderNode *decor;
    u8 pad18[0x18];
    RenderNode *portraits[2];
};
typedef char ResultDrawerSpan[(sizeof(ResultDrawer)==0x38 && offsetof(ResultDrawer, portraits)==0x30) ? 1 : -1];

extern tcb_record *D_0058D4EC[];
extern const char D_0046AEE0[], D_0046AEF0[];
extern void FUN_002587f0(tcb_record *), FUN_00257e30(tcb_record *), FUN_00257da0(tcb_record *);
extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
extern void *memset_001258f8(void *, int, u32);
extern s32 FUN_0021c460(s32);

s32 FUN_0025a7c0(s32 first, s32 second)
{
    PanelAssets *assets = D_0046FDFC;
    u32 slot = (u32)D_0058D4EC;
    PanelState *parent;
    ResultDrawer *draw;
    u8 *base;
    s32 variant;
    s32 index;

    if (*(tcb_record **)slot) {
        return 0;
    }
    *(tcb_record **)slot = register_tcb(FUN_002587f0, FUN_00257e30, 0x5410, 0x1000, 0x02000000, D_0046AEE0);
    parent = (PanelState *)((u8 *)*(tcb_record **)slot + 0x30);
    memset_001258f8(parent, 0, 0x38);
    parent->render_task = (PanelRenderTask *)register_tcb(FUN_00257da0, 0, 0x3a30, 0x1000, 0x02000008, D_0046AEF0);
    draw = (ResultDrawer *)((u8 *)parent->render_task + 0x30);
    memset_001258f8(draw, 0, 0x38);
    draw->parent = parent;
    parent->phase = 0;
    parent->characters[0] = first;
    parent->characters[1] = second;
    base = assets->translation_base;
    D_00470704 = base;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(base, 0x04000000);
    D_00470238 = 0;
    index = 0x59 + (find_character_animation_scale_key_index(first) & 1);
    draw->primary = build_render_node_from_source(assets->resources->sources[index], 0.0f);
    draw->plate = build_render_node_from_source(assets->resources->sources[0x36], 0.0f);
    draw->decor = build_render_node_from_source(assets->resources->sources[0x3c], 0.0f);
    draw->left_panel = build_render_node_from_source(assets->resources->sources[0x38], 0.0f);
    draw->right_panel = build_render_node_from_source(assets->resources->sources[0x3a], 0.0f);

    variant = FUN_0021c460(first);
    if (variant == -1) {
        variant = 2;
    }
    if (find_character_animation_scale_key_index(first) & 1) {
        index = variant + 0x1d;
    } else {
        index = variant + 0x1a;
    }
    draw->portraits[0] = build_render_node_from_source(assets->resources->sources[index], 0.0f);

    variant = FUN_0021c460(second);
    if (variant == -1) {
        variant = 2;
    }
    if (find_character_animation_scale_key_index(first) & 1) {
        index = variant + 0x20;
    } else {
        index = variant + 0x23;
    }
    draw->portraits[1] = build_render_node_from_source(assets->resources->sources[index], 0.0f);
    return 1;
}
