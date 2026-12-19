#include "m2c_prelude.h"

enum { X, Y, Z };
/* Preserve the retail 16-byte VU slot. Only XYZ enters the position packet. */
typedef union { u128 slot; f32 xyz[3]; } RenderVector;
typedef char RenderVectorSize[(sizeof(RenderVector) == 0x10) ? 1 : -1];
typedef struct { u8 prefix[0x10]; s16 w, h; } Sprite;
typedef struct { u8 prefix[0x14]; u32 table_offset; } Atlas;

extern s32 update_gs_display_mode(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_00136e80(u32, const void *, s32, u64, u64);
extern void append_vu_render_record(const f32 *, const f32 *);

void FUN_003053d0(void *center_pointer, s32 resource_address, s32 index, s32 translation)
{
    RenderVector end_uv, start_uv, bottom, top;
    s32 old_mode = update_gs_display_mode(0);
    u8 *resource = (u8 *)(u32)resource_address;
    const f32 *center = center_pointer;
    const Atlas *atlas = (const Atlas *)resource;
    const u32 *table = (const u32 *)(resource + atlas->table_offset);
    const Sprite *sprite = (const Sprite *)(resource + table[index]);
    f32 *top_y = &top.xyz[Y];

    top.xyz[X] = center[X] - 0.5f * (f32)sprite->w - 0.5f;
    *top_y = center[Y] - 0.5f * (f32)sprite->h - 0.5f;
    top.xyz[Z] = center[Z];
    start_uv.xyz[X] = 0.0f;
    start_uv.xyz[Y] = 0.0f;
    start_uv.xyz[Z] = 1.0f;

    bottom.xyz[X] = 0.5f + (top.xyz[X] + (f32)sprite->w);
    bottom.xyz[Y] = 0.5f + (*top_y + (f32)sprite->h);
    bottom.xyz[Z] = center[Z];
    end_uv.xyz[X] = (f32)sprite->w;
    end_uv.xyz[Y] = (f32)sprite->h;
    end_uv.xyz[Z] = 1.0f;

    set_resource_translation_context(resource, translation);
    FUN_00136e80(0x40000C26, 0, index, 0x44,
                 0xaULL | ((u64)(sprite->w - 1) << 14) | ((u64)(sprite->h - 1) << 34));
    append_vu_render_record(top.xyz, start_uv.xyz);
    append_vu_render_record(bottom.xyz, end_uv.xyz);
    update_gs_display_mode(old_mode);
}
