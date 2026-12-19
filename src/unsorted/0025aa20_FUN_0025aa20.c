#include "m2c_prelude.h"
#include "preview_panel_task.h"
typedef struct { u8 pad00[0x14]; void **models; u32 pad18; void **timelines; } PreviewBank;
typedef struct { u8 pad00[0xE60]; u8 *header; u32 padE64; PreviewBank *bank; } PreviewAssets;
typedef struct { u8 pad00[0x30]; u8 *record; u8 pad34[0xC]; } RenderRecordNode;
extern PreviewTask *volatile D_0058D4E8[];
extern PreviewAssets *D_0046FDFC;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern u32 D_0047035C;
extern const char D_0046AF00[], D_0046AF10[];
extern void FUN_002596a0(PreviewTask *), FUN_00258ac0(PreviewTask *), FUN_00258c20(PreviewTask *);
extern PreviewTask *register_tcb(void (*)(PreviewTask *), void (*)(PreviewTask *), u32, u32, u32, const char *);
extern void *memset_001258f8(void *, int, u32);
extern void set_resource_translation_context(u8 *, s32);
extern PreviewNode *build_render_node_from_source(void *, f32);
extern RenderRecordNode *acquire_render_record_node(void *, f32);
extern s32 find_character_animation_scale_key_index(s32);
extern void FUN_002544a0(u8 *, s32);

s32 FUN_0025aa20(u32 character)
{
    PreviewAssets *assets;
    PreviewState *preview;
    PreviewDrawingState *draw;
    /* The preview owner is a single shared four-byte TCB pointer cell. */
    u32 singleton_address = (u32)D_0058D4E8;
    u8 *header;
    assets = D_0046FDFC;
    if (*(PreviewTask *volatile *)singleton_address)
        return 0;
    *(PreviewTask *volatile *)singleton_address = register_tcb(FUN_002596a0, FUN_00258c20, 0x5410, 0x1000, 0x02000000, D_0046AF00);
    preview = (PreviewState *)((u8 *)*(PreviewTask *volatile *)singleton_address + 0x30);
    memset_001258f8(preview, 0, D_0047035C);
    preview->duration = 30.0f;
    preview->action_timeout = 120.0f;
    preview->character = character;
    preview->style[0] = 8;
    preview->style[1] = 8;
    preview->style[2] = 8;
    preview->style[3] = 8;
    preview->style[4] = 8;
    preview->drawing_task = register_tcb(FUN_00258ac0, 0, 0x3A30, 0x1000, 0x02000008, D_0046AF10);
    draw = (PreviewDrawingState *)((u8 *)preview->drawing_task + 0x30);
    memset_001258f8(draw, 0, D_0047035C);
    draw->parent = preview;
    header = assets->header;
    D_00470704 = header;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x04000000);
    D_00470238 = 0;
    draw->screen = build_render_node_from_source(assets->bank->models[2], 0.0f);
    find_character_animation_scale_key_index(preview->character);
    draw->auxiliary = (void *)acquire_render_record_node(assets->bank->timelines[14], 0.0f);
    FUN_002544a0(((RenderRecordNode *)(void *)draw->auxiliary)->record, preview->character);
    draw->banner = build_render_node_from_source(assets->bank->models[22], 0.0f);
    draw->detail = build_render_node_from_source(assets->bank->models[8], 0.0f);
    return 1;
}
