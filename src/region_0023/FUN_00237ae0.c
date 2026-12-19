#include "m2c_prelude.h"

M2C_UNK FUN_00253fc0();
M2C_UNK collect_and_render_records_for_node();
M2C_UNK memset_001258f8();
extern s32 D_0046FDFC;

typedef struct {
    f32 x, y, z, w;
    f32 r, g, b, a;
    u8 pad20[0x10];
    u32 flags;
    s16 index;
    u8 pad36[0xA];
} RenderParams;

void FUN_00237ae0(void *arg0)
{
    RenderParams params;
    s32 temp_s1;
    s32 record;
    s32 offset;
    temp_s1 = D_0046FDFC;
    collect_and_render_records_for_node(*(s32 *)((u8 *)arg0 + 0x10));
    if (!(*(f32 *)arg0 < 8.0f)) {
        offset = *(s32 *)((u8 *)arg0 + 0x20) * 4;
        record = *(s32 *)((u8 *)(offset + temp_s1) + 0xEC0);
        memset_001258f8(&params, 0, 0x40);
        params.r = 1.0f;
        params.x = 564.0f;
        params.g = 1.0f;
        params.b = 1.0f;
        params.a = 1.0f;
        params.y = 371.0f;
        params.flags |= 0x30001;
        params.index = *(s32 *)((u8 *)arg0 + 0x24);
        FUN_00253fc0(record, &params);
    }
}
