/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2E4030.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Vec4r {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4r;
extern Vec4r D_00456E80;
extern Vec4r D_00456E90;
extern Vec4r D_00456EA0;
extern void func_00134690(s32, s32, void *, s32, s32, s32);
extern void func_00135D40(void *, void *, void *);
extern f32 FUN_0012e750(s32);
extern f32 FUN_0012e700(s32);
extern void flush_render_packet_batch(void);
extern void prepare_dual_context_records(s32);
void FUN_002e40d0(u8 *a0) {
    Vec4r pos;
    Vec4r uv;
    Vec4r col;
    s32 a;
    s32 b;
    s32 i;

    pos = D_00456E80;
    uv = D_00456E90;
    col = D_00456EA0;
    i = 0;
    do {
        func_00134690(1, 0x100C36, 0, -1, 0x44, 5);
        a = (f32)(i << 16) / 16.0f;
        b = (f32)((i + 1) << 16) / 16.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        uv.x = 0.43554688f;
        uv.y = 0.43554688f;
        col.w = 1.0f;
        func_00135D40(&pos, &col, &uv);
        pos.x = 160.0f * FUN_0012e750(b);
        pos.y = 160.0f * FUN_0012e700(b);
        uv.x = 0.43554688f + 0.30298912525177f * FUN_0012e750(b + 0x8000);
        uv.y = 0.43554688f + 0.30298912525177f * FUN_0012e700(b + 0x8000);
        col.w = 1.0f;
        func_00135D40(&pos, &col, &uv);
        pos.x = 160.0f * FUN_0012e750(a);
        pos.y = 160.0f * FUN_0012e700(a);
        uv.x = 0.43554688f + 0.30298912525177f * FUN_0012e750(a + 0x8000);
        uv.y = 0.43554688f + 0.30298912525177f * FUN_0012e700(a + 0x8000);
        func_00135D40(&pos, &col, &uv);
        pos.x = 230.0f * FUN_0012e750(b);
        pos.y = 230.0f * FUN_0012e700(b);
        uv.x = 0.43554688f + 0.43554688f * FUN_0012e750(b + 0x8000);
        uv.y = 0.43554688f + 0.43554688f * FUN_0012e700(b + 0x8000);
        col.w = 1.0f;
        func_00135D40(&pos, &col, &uv);
        pos.x = 230.0f * FUN_0012e750(a);
        pos.y = 230.0f * FUN_0012e700(a);
        uv.x = 0.43554688f + 0.43554688f * FUN_0012e750(a + 0x8000);
        uv.y = 0.43554688f + 0.43554688f * FUN_0012e700(a + 0x8000);
        func_00135D40(&pos, &col, &uv);
        flush_render_packet_batch();
        i++;
    } while ((f32)i < 16.0f);
    prepare_dual_context_records(2);
}
