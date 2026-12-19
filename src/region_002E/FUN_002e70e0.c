#include "m2c_prelude.h"

void push_vu_register_state(void *);
void set_resource_translation_context(void *, s32);
void FUN_00136e80(s32, void *, s32, s32, s32);
void append_vu_render_record(void *, void *);
void flush_render_packet_batch(void);
void pop_vu_register_states(s32);
extern u8 D_003F0800[];
typedef struct { f32 x, y, z, w; } Vec4;
extern Vec4 D_00456F10, D_00456F20, D_00456F30;

void FUN_002e70e0(u8 **arg0, f32 fparg0)
{
    Vec4 pos = D_00456F10;
    Vec4 uv = D_00456F20;
    Vec4 color = D_00456F30;
    u8 *base;
    u8 *resource;
    color.w = fparg0;
    push_vu_register_state(D_003F0800);
    set_resource_translation_context(*arg0, 0x1000);
    base = *arg0;
    resource = base + ((s32 *)(*(u8 **)(base + 0x14) + (s32)base))[4 - *(s32 *)(base + 0x18)];
    FUN_00136e80(0x40000E24, &color, 4, 0x44, 5);
    pos.x = 300.0f - (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos.y = 225.0f - (f32)*(s16 *)(resource + 0x12) / 2.0f;
    uv.x = 0.5f;
    uv.y = 0.5f;
    append_vu_render_record(&pos, &uv);
    pos.x = 300.0f + (f32)*(s16 *)(resource + 0x10) / 2.0f;
    pos.y = 225.0f + (f32)*(s16 *)(resource + 0x12) / 2.0f;
    uv.x = (f32)*(s16 *)(resource + 0x10) - 0.5f;
    uv.y = (f32)*(s16 *)(resource + 0x12) - 0.5f;
    append_vu_render_record(&pos, &uv);
    flush_render_packet_batch();
    pop_vu_register_states(1);
}
