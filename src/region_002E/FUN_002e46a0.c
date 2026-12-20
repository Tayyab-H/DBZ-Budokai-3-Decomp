/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2E4030.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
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
extern void func_00134690(s32, s32, void *, s32, s32, s32);
extern void func_00135D40(void *, void *, void *);
extern f32 FUN_0012e750(s32);
extern f32 FUN_0012e700(s32);
extern void flush_render_packet_batch(void);
extern Vec4r D_00456E50;
extern Vec4r D_00456E60;
extern Vec4r D_00456E70;
extern u8 D_0046F4A8[];
extern void set_resource_translation_context(s32, s32);
void FUN_002e46a0(u8 *a0, s16 a1) {
    Vec4r pos;
    Vec4r uv;
    Vec4r col;
    s32 a;
    s32 b;
    s32 i;
    u8 *p;

    pos = D_00456E50;
    uv = D_00456E60;
    col = D_00456E70;
    set_resource_translation_context(*(s32 *)(a0 + 4), 0x7000);
    i = 0;
    p = &D_0046F4A8[a1];
    do {
        func_00134690(1, 0x100C36, 0, *p, 0x44, 5);
        a = (f32)(i << 16) / 16.0f;
        b = (f32)((i + 1) << 16) / 16.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        uv.x = 0.2900390625f;
        uv.y = 0.2900390625f;
        col.w = 1.0f;
        func_00135D40(&pos, &col, &uv);
        pos.x = 160.0f * FUN_0012e750(b);
        pos.y = 160.0f * FUN_0012e700(b);
        uv.x = 0.2900390625f + 0.20176631212234497f * FUN_0012e750(b + 0x8000);
        uv.y = 0.2900390625f + 0.20176631212234497f * FUN_0012e700(b + 0x8000);
        col.w = 1.0f;
        func_00135D40(&pos, &col, &uv);
        pos.x = 160.0f * FUN_0012e750(a);
        pos.y = 160.0f * FUN_0012e700(a);
        uv.x = 0.2900390625f + 0.20176631212234497f * FUN_0012e750(a + 0x8000);
        uv.y = 0.2900390625f + 0.20176631212234497f * FUN_0012e700(a + 0x8000);
        func_00135D40(&pos, &col, &uv);
        pos.x = 230.0f * FUN_0012e750(b);
        pos.y = 230.0f * FUN_0012e700(b);
        uv.x = 0.2900390625f + 0.2900390625f * FUN_0012e750(b + 0x8000);
        uv.y = 0.2900390625f + 0.2900390625f * FUN_0012e700(b + 0x8000);
        col.w = 1.0f;
        func_00135D40(&pos, &col, &uv);
        pos.x = 230.0f * FUN_0012e750(a);
        pos.y = 230.0f * FUN_0012e700(a);
        uv.x = 0.2900390625f + 0.2900390625f * FUN_0012e750(a + 0x8000);
        uv.y = 0.2900390625f + 0.2900390625f * FUN_0012e700(a + 0x8000);
        func_00135D40(&pos, &col, &uv);
        flush_render_packet_batch();
        i++;
    } while ((f32)i < 16.0f);
}
