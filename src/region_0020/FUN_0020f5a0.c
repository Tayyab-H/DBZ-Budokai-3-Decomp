/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_20A4D0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern u8 D_00568C90[];
#ifndef S128_DEFINED
#define S128_DEFINED
#endif
typedef struct { s32 a; s32 b; s32 v; s32 c; } F300E;
typedef struct { u8 pad[0x14]; F300E *e; } F300D;
typedef struct { u8 pad[0x46C]; F300D *d[1]; } F300C;
s32 func_0020B020(u8 *, s32, s32);
void populate_object_resource_match_indices(void *, s32, s32);
s32 create_motion_object(void *, s32, s32);
void FUN_0020f5a0(u8 *a) {
    s32 t = *(s16 *)(a + 0x90) * 133;
    u8 *v = *(u8 **)(a + 0x6C);
    u8 *s0 = D_00568C90 + (t << 6);
    f32 one;
    f32 m;
    u32 k;
    s32 hi;

    *(s32 *)(s0 + 0x8C) = func_0020B020(*(u8 **)(v + 0x1350), *(s16 *)(a + 0x9A), *(s16 *)(a + 0xA6));
    *(s32 *)(s0 + 0x9C) = create_motion_object(*(void **)(s0 + 0x94), 0, 0);
    populate_object_resource_match_indices(*(void **)(s0 + 0x9C), 0, *(s32 *)(s0 + 0x8C));
    k = *(s16 *)(a + 0xAC) | 0x10000;
    *(s32 *)(s0 + 0x2100) = k;
    *(s32 *)(s0 + 0x20FC) = 0x3F800000;
    one = 1.0f;
    m = -one;
    *(f32 *)(s0 + 0x20F0) = m;
    *(f32 *)(s0 + 0x20F4) = m;
    k = *(s32 *)(s0 + 0x2100);
    hi = ((s32)k >> 0x10) - 1;
    *(f32 *)(s0 + 0x20F8) = (f32)(*(F300C **)(s0 + 0x9C))->d[hi]->e[k & 0xFFFF].v;
}
