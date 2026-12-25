/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/unk_12EC10.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: types and packet construction reconstructed against retail. */
#include "common.h"
typedef struct {
    s32 u0, v0, p08, p0C;
    s32 x0, y0, p18, z0;
    s32 u1, v1, p28, p2C;
    u32 rgba;
    s32 p34, q, p3C;
    s32 x1, y1, z1, p4C;
} Spr;
extern u32 D_00470414, D_00470418;
extern s8 D_0047A5C0[];
extern u32 D_0047ACC0[];
extern Spr D_00340390[];
extern u16 D_00340380[], D_003402E0[];
extern s32 enqueue_dma_transfer(u32,u32,u32,u32,u32,u32,u32,u32);
void FUN_0012ecb0(void)
{
    f32 sx;
    f32 sy;
    s32 x;
    s32 y;
    s32 n;
    u32 *col;
    s8 *c;
    Spr *p;
    s32 ox;
    s32 oy;
    s8 ch;
    s32 u;
    s32 v;
    s32 px;
    s32 py;
    sx = (16.0f * (f32)D_00470414) / 64.0f;
    sy = 16; sy = (sy * D_00470418) / 28.0f;
    c = D_0047A5C0;
    col = D_0047ACC0;
    p = (Spr *)((u32)D_00340390 | 0x20000000);
    n = 0;
    ox = (0x800 - D_00470414 / 2u) << 4;
    oy = (0x800 - D_00470418 / 2u) << 4;
    for (y=0; y<28; y++) {
        for (x=0; x<64; col++, x++) {
            ch = *c++;
            if (ch) {
                u = (ch & 0xF) << 7;
                v = (ch & 0xF0) << 3;
                px = ox + (s32)(x*sx);
                py = oy + (s32)(y*sy);
                p->u0 = u;
                p->v0 = v;
                p->x0 = px;
                p->y0 = py;
                p->z0 = 0x8000;
                p->u1 = u + 0x80;
                p->v1 = v + 0x80;
                p->rgba = *col;
                p->q = 1;
                p->x1 = (s32)(px + sx);
                p->y1 = (s32)(py + sy);
                p->z1 = -1;
                p->p4C = 0;
                p++;
                n++;
            }
        }
    }
    if (n) {
        u16 *packet;
        p = (Spr *)((u32)D_00340380 | 0x20000000);
        ((u16 *)p)[0] = (u16)(n | 0x8000);
        n = (n * 5) + 10;
        p = (Spr *)((u32)D_003402E0 | 0x20000000);
        packet = (u16 *)p;
        packet[0] = (u16)(n + 1);
        packet[6] = (u16)n;
        { u32 queue=0, channel=1, direction=1, mode=1; enqueue_dma_transfer(queue,channel,direction,mode,(u32)D_003402E0,0,0,0); }
    }
}