#include "m2c_prelude.h"

typedef union { unsigned __int128 block; struct { f32 x,y,z,w; } v; } Quad;
typedef struct { u8 pad0[0x10]; s16 width,height; } SpriteTexture;
typedef struct { u8 pad0[0x14]; s32 offsets, base_id; } SpriteBank;
typedef struct { u8 pad0[0x18]; SpriteBank *bank; u8 pad1c[4]; u64 enabled; } MenuState;
typedef struct { f32 scroll,range; } ScrollState;

extern const Quad D_00455300,D_00455310,D_00455320,D_00455330,D_00455340;
extern const s16 D_0046EB80[];
extern MenuState *D_00470908;
extern void set_resource_translation_context(u8 *,s32);
extern void queue_gs_scissor_rect(f32 *,u32);
extern void FUN_00136e80(u32,const void *,s32,u64,u64);
extern void append_vu_render_record(const void *,const void *);
extern void flush_render_packet_batch(void);

void FUN_002b5620(ScrollState *state)
{
    MenuState *menu = D_00470908;
    Quad scissor,pos0,pos1,uv0,uv1;
    f32 total = 0.0f;
    s32 i;
    const s16 *id;
    f32 *y0,*y1,*h;
    {
      u32 source = (u32)&D_00455300;
      u32 dst = (u32)&scissor;
      *(unsigned __int128 *)dst = *(const unsigned __int128 *)source;
      queue_gs_scissor_rect((f32 *)dst,0);
    }
    {
        { const Quad *s0=&D_00455310; Quad *d0=&pos0; *d0=*s0; }
        { const Quad *s1=&D_00455320; Quad *d1=&pos1; *d1=*s1; }
        { const Quad *s2=&D_00455330; Quad *d2=&uv0; *d2=*s2; }
        { const Quad *s3=&D_00455340; Quad *d3=&uv1; *d3=*s3; }
    }
    set_resource_translation_context((u8 *)menu->bank,0xff00);
    id = D_0046EB80;
    i = 0;
    y0 = &pos0.v.y;
    y1 = &pos1.v.y;
    h = &uv1.v.y;
    do {
        if (menu->enabled & (1ull << i)) {
            f32 scroll=state->scroll;
            s32 record_id=*id;
            SpriteBank *bank=menu->bank;
            f32 accum_y=58.0f+total;
            s32 base_id=bank->base_id;
            s32 idx=record_id-base_id;
            f32 y=accum_y-scroll;
            u32 raw_offset=bank->offsets;
            u32 table=raw_offset+(u32)bank;
            u32 *entry=(u32 *)table+idx;
            u32 texofs=*entry;
            SpriteTexture *tex=(SpriteTexture *)((u32)bank+texofs);
            f32 height=(f32)tex->height;
            *y0 = y;
            total += 5.0f + height;
            *y1 = y + height;
            if (!(y < 48.0f - height) && y <= 355.0f) {
                pos1.v.x = pos0.v.x + (f32)tex->width;
                uv1.v.x = (f32)tex->width;
                *h = (f32)tex->height;
                FUN_00136e80(0x40001e24,0,record_id,0x44,5);
                append_vu_render_record(&pos0,&uv0);
                append_vu_render_record(&pos1,&uv1);
                flush_render_packet_batch();
            }
        }
        i++;
        id++;
    } while (i < 60);
    queue_gs_scissor_rect(0,0);
    total += 5.0f;
    {
        f32 range;
        if (total < 307.0f)
            range=0.0f;
        else
            range=total-307.0f;
        state->range = range;
    }
}
