#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { u8 gap[0x14]; u8 *header; } DrawAssets;
typedef struct DrawState DrawState;
extern DrawAssets *D_0047096C;
extern const Vec4 D_00458070, D_00458080, D_00458090, D_004580A0;
extern void set_resource_translation_context(u8 *, s32);
extern s32 update_gs_display_mode(s32);
extern void FUN_00136e80(u32, const Vec4 *, s32, s64, u64);
extern void append_vu_render_record(const Vec4 *, const Vec4 *);
extern void flush_render_packet_batch(void);

void FUN_002f4150(DrawState *draw, s32 style)
{
    Vec4 pos0 = D_00458070;
    Vec4 pos1 = D_00458080;
    Vec4 uv0 = D_00458090;
    Vec4 uv1 = D_004580A0;
    Vec4 color;
    s32 mode;
    s32 index = (s16)style;
    DrawAssets *assets = D_0047096C;
    u8 *base = assets->header;
    s32 slot = index - *(s32 *)(base + 0x18);
    s32 *table = (s32 *)(*(u32 *)(base + 0x14) + (u32)base);
    u8 *resource = base + table[slot];

    pos0.x = 300.0f - (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos1.x = 300.0f + (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos0.y = 180.0f - (f32)*(s16 *)(resource + 0x12) / 2.0f;
    pos1.y = 180.0f + (f32)*(s16 *)(resource + 0x12) / 2.0f;
    pos1.z = 100.0f;
    pos0.z = 100.0f;
    uv1.x = (f32)*(s16 *)(resource + 0x10) - 1.0f;
    uv1.y = (f32)*(s16 *)(resource + 0x12) - 1.0f;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f;
    set_resource_translation_context(assets->header, 0x5800);
    mode = update_gs_display_mode(0);
    FUN_00136e80(0x40000924U, &color, index, 0x44, 5);
    append_vu_render_record(&pos0, &uv0);
    append_vu_render_record(&pos1, &uv1);
    flush_render_packet_batch();
    update_gs_display_mode(mode);
}
