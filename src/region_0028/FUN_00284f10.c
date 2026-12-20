/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_284AA0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Vec4f {
    f32 x, y, z, w;
} Vec4f __attribute__((aligned(16)));
typedef struct Model {
    char pad0[0x14];
    void **f14;
} Model;
typedef struct DispEnt {
    void *p;
    s32 f4;
    s16 f8;
} DispEnt;
typedef struct Disp {
    Model *f0;
    s32 f4;
    char pad8[0x14 - 0x8];
    void *f14[11];
    void *f40;
    DispEnt ent[13];
    char padE0[0x266 - 0xE0];
    s8 f266;
    s8 f267;
    s8 f268;
    char pad269[0x280 - 0x269];
    f32 f280;
    f32 f284;
} Disp;
extern void func_00134690(s32, s32, Vec4f *, s32, s32, s32);
extern void flush_render_packet_batch(void);
extern Vec4f D_00453570;
extern Vec4f D_00453580;
extern Vec4f D_00453590;
extern s32 build_sofdec_frame_transfer_packet(s32);
extern void func_00135D40(void *, void *, void *);
extern f32 FUN_0012e750(s32);
extern f32 FUN_0012e700(s32);
extern void prepare_dual_context_records(s32);
void FUN_00284f10(Disp *d) {
    Vec4f pos;
    Vec4f uv;
    Vec4f col;
    s32 a;
    s32 b;
    s32 i;
    s32 r;

    pos = D_00453570;
    uv = D_00453580;
    col = D_00453590;
    if (*(s32 *)(*(u8 **)((u8 *)d + 0x230) + 0x30) >= 0) {
        r = build_sofdec_frame_transfer_packet(*(s32 *)(*(u8 **)((u8 *)d + 0x230) + 0x30));
        switch (r) {
        default:
            return;
        case 1:
        case 2:
            i = 0;
            do {
                func_00134690(1, 0x100C36, 0, -1, 0x44, 5);
                a = (f32)(i << 16) / 16.0f;
                b = (f32)((i + 1) << 16) / 16.0f;
                pos.x = 0.0f;
                pos.y = 0.0f;
                uv.x = 0.43554688f;
                uv.y = 0.43554688f;
                col.w = d->f284;
                func_00135D40(&pos, &col, &uv);
                pos.x = 160.0f * FUN_0012e750(b);
                pos.y = 160.0f * FUN_0012e700(b);
                uv.x = 0.43554688f + 0.2903645932674408f * FUN_0012e750(b + 0x8000);
                uv.y = 0.43554688f + 0.2903645932674408f * FUN_0012e700(b + 0x8000);
                col.w = 0.6f * d->f284;
                func_00135D40(&pos, &col, &uv);
                pos.x = 160.0f * FUN_0012e750(a);
                pos.y = 160.0f * FUN_0012e700(a);
                uv.x = 0.43554688f + 0.2903645932674408f * FUN_0012e750(a + 0x8000);
                uv.y = 0.43554688f + 0.2903645932674408f * FUN_0012e700(a + 0x8000);
                func_00135D40(&pos, &col, &uv);
                pos.x = 240.0f * FUN_0012e750(b);
                pos.y = 240.0f * FUN_0012e700(b);
                uv.x = 0.43554688f + 0.43554688f * FUN_0012e750(b + 0x8000);
                uv.y = 0.43554688f + 0.43554688f * FUN_0012e700(b + 0x8000);
                col.w = 0.0f;
                func_00135D40(&pos, &col, &uv);
                pos.x = 240.0f * FUN_0012e750(a);
                pos.y = 240.0f * FUN_0012e700(a);
                uv.x = 0.43554688f + 0.43554688f * FUN_0012e750(a + 0x8000);
                uv.y = 0.43554688f + 0.43554688f * FUN_0012e700(a + 0x8000);
                func_00135D40(&pos, &col, &uv);
                flush_render_packet_batch();
                i++;
            } while ((f32)i < 16.0f);
            prepare_dual_context_records(2);
            break;
        }
    }
}
