#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
extern Vec4 D_00456330, D_00456340, D_00456350, D_00456360;
void set_resource_translation_context(u8 *, s32);
s32 update_gs_display_mode(s32);
void FUN_00136e80(s32, void *, s32, s32, s32);
void append_vu_render_record(Vec4 *, Vec4 *);
void flush_render_packet_batch(void);

void FUN_002bffd0(u8 *arg0, s32 arg1)
{
    Vec4 pos0 = D_00456330;
    Vec4 pos1 = D_00456340;
    Vec4 uv0 = D_00456350;
    Vec4 uv1 = D_00456360;
    Vec4 color;
    s32 index;
    s32 saved;
    s32 selected;
    u8 *base;
    u8 *resource;
    f32 alpha;
    if (arg1) selected = *(s32 *)(arg0 + 0x10);
    else selected = *(s32 *)(arg0 + 0x14);
    index = (s16)selected;
    if (index != -1) {
        base = *(u8 **)(arg0 + 4);
        resource = base + ((s32 *)((u8 *)(*(s32 *)(base + 0x14)) + (s32)base))[index - *(s32 *)(base + 0x18)];
        pos0.x = *(f32 *)(arg0 + 0x20) - (f32)*(s16 *)(resource + 0x10) / 2.0f;
        pos1.x = *(f32 *)(arg0 + 0x20) + (f32)*(s16 *)(resource + 0x10) / 2.0f;
        pos0.y = *(f32 *)(arg0 + 0x24) - (f32)*(s16 *)(resource + 0x12) / 2.0f;
        pos1.y = *(f32 *)(arg0 + 0x24) + (f32)*(s16 *)(resource + 0x12) / 2.0f;
        pos0.z = pos1.z = *(f32 *)(arg0 + 0x28) - (f32)arg1;
        uv1.x = (f32)*(s16 *)(resource + 0x10) - 0.5f;
        uv1.y = (f32)*(s16 *)(resource + 0x12) - 0.5f;
        color.x = *(f32 *)(arg0 + 0x30);
        color.y = *(f32 *)(arg0 + 0x34);
        color.z = *(f32 *)(arg0 + 0x38);
        if (arg1) alpha = 1.0f - *(f32 *)(arg0 + 0x18);
        else alpha = *(f32 *)(arg0 + 0x18);
        color.w = *(f32 *)(arg0 + 0x3C) * alpha;
        if (!(color.w <= 0.0f)) {
            set_resource_translation_context(*(u8 **)(arg0 + 4), 0xFE00);
            saved = update_gs_display_mode(0);
            FUN_00136e80(0x40000924, &color, index, 0x44, 5);
            append_vu_render_record(&pos0, &uv0);
            append_vu_render_record(&pos1, &uv1);
            flush_render_packet_batch();
            update_gs_display_mode(saved);
        }
    }
}
