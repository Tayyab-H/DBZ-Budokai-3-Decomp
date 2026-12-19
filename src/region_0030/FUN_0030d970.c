#include "m2c_prelude.h"
typedef struct { f32 x, y, z, w; } Vec4;

void set_resource_translation_context(void *, s32);
void FUN_00136e80(s32, void *, s32, s32, s32);
void append_vu_render_record(void *, void *);
void flush_render_packet_batch(void);
extern Vec4 D_00459100;
extern Vec4 D_00459110;
extern Vec4 D_00459120;
extern Vec4 D_00459130;

void FUN_0030d970(u8 *arg0)
{
    Vec4 pos0 = D_00459100;
    Vec4 pos1 = D_00459110;
    Vec4 uv0 = D_00459120;
    Vec4 uv1 = D_00459130;
    s32 index;
    u8 *base;
    u8 *resource;
    set_resource_translation_context(*(u8 **)(arg0 + 4), 0x3000);
    index = *(s16 *)(arg0 + 0xA) + *(s16 *)(arg0 + 0xC);
    base = *(u8 **)(arg0 + 4);
    resource = base + ((s32 *)(*(u8 **)(base + 0x14) + (s32)base))[index - *(s32 *)(base + 0x18)];
    pos0.x = *(f32 *)(arg0 + 0x18) - (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos1.x = *(f32 *)(arg0 + 0x18) + (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos0.y = *(f32 *)(arg0 + 0x1C) - (f32)*(s16 *)(resource + 0x12) / 2.0f;
    pos1.y = *(f32 *)(arg0 + 0x1C) + (f32)*(s16 *)(resource + 0x12) / 2.0f;
    uv1.x = (f32)*(s16 *)(resource + 0x10) - 0.5f;
    uv1.y = (f32)*(s16 *)(resource + 0x12) - 0.5f;
    FUN_00136e80(0x40000C20, 0, index, 0x44, 5);
    append_vu_render_record(&pos0, &uv0);
    append_vu_render_record(&pos1, &uv1);
    flush_render_packet_batch();
}
