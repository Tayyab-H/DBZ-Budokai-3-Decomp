#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
extern Vec4 D_00459160, D_00459170, D_00459180, D_00459190;
extern f32 D_0047042C, D_00470430;
void set_resource_translation_context(u8 *, s32);
void FUN_00136e80(s32, s32, s32, s32, s32);
void append_vu_render_record(Vec4 *, Vec4 *);
void flush_render_packet_batch(void);

void FUN_0030d7d0(u8 *arg0)
{
    Vec4 pos0 = D_00459160;
    Vec4 pos1 = D_00459170;
    Vec4 uv0 = D_00459180;
    Vec4 uv1 = D_00459190;
    s32 index;
    u8 *base;
    u8 *resource;
    base = *(u8 **)(arg0 + 4);
    index = (s16)(*(s32 *)(base + 0x10) - 1);
    resource = base + ((s32 *)(*(u8 **)(base + 0x14) + (s32)base))[index - *(s32 *)(base + 0x18)];
    pos0.x = (D_0047042C - (f32)*(s16 *)(resource + 0x10)) / 2.0f;
    pos1.x = (D_0047042C + (f32)*(s16 *)(resource + 0x10)) / 2.0f;
    pos0.y = (D_00470430 - (f32)*(s16 *)(resource + 0x12)) / 2.0f;
    pos1.y = (D_00470430 + (f32)*(s16 *)(resource + 0x12)) / 2.0f;
    uv1.x = (f32)*(s16 *)(resource + 0x10) - 0.5f;
    uv1.y = (f32)*(s16 *)(resource + 0x12) - 0.5f;
    set_resource_translation_context(*(u8 **)(arg0 + 4), 0x1000);
    FUN_00136e80(0x40000C20, 0, index, 0x44, 5);
    append_vu_render_record(&pos0, &uv0);
    append_vu_render_record(&pos1, &uv1);
    flush_render_packet_batch();
}
