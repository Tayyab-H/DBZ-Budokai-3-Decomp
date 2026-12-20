/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/a2d.c;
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
extern void func_0022B900(s32 *, f32, s32 *);
extern s32 D_004706D8;
extern s32 *D_004706D0;
extern s32 D_004706D4;
extern u8 *D_004706CC;
typedef struct F4 { f32 v[4]; } F4;
typedef struct QuadA { s32 v[8]; } __attribute__((aligned(16))) QuadA;
extern s32 *D_004706AC;
extern s32 D_004706B8;
extern void *D_004706E0;
extern s32 D_004706EC;
extern s32 build_render_node_from_source(s32, f32);
extern s32 D_004706B0;
extern s32 D_004706E4;
static inline void A2d_PushFlags(s32 a0, s32 a1) {
    s32 *st = D_004706D0;

    D_004706D0 = st + 1;
    st[1] &= ~a0;
    st[1] |= a0;
    st[1] &= ~a1;
    D_004706D8 += 1;
}
s32 build_render_node_from_source(s32 a0, f32 f) {
    s32 *s2;
    s32 s1;
    s32 *s0;
    u8 *top;
    s32 n;

    n = D_004706E4;
    s2 = ((s32 **)D_004706E0)[n];
    D_004706E4 = n + 1;
    if (n + 1 == D_004706EC) {
        D_004706E4 = 0;
    }
    memset_001258f8(s2, 0, 0x40);
    if (a0 != 0) {
        if (((s32 *)a0)[2] != 0) {
            s2[10] = build_render_node_from_source(((s32 *)a0)[2], f);
        }
        top = D_004706CC;
        D_004706CC = top + 0x50;
        *(F4 *)(top + 0x50) = *(F4 *)(top + 0x0);
        *(QuadA *)(top + 0x60) = *(QuadA *)(top + 0x10);
        *(F4 *)(top + 0x80) = *(F4 *)(top + 0x30);
        *(F4 *)(top + 0x90) = *(F4 *)(top + 0x40);
        D_004706D4 += 1;
        A2d_PushFlags(0, -1);
        s1 = ((s32 *)a0)[4];
        s0 = ((s32 **)D_004706AC)[D_004706B0];
        D_004706B0 = D_004706B0 + 1;
        if (D_004706B0 == D_004706B8) {
            D_004706B0 = 0;
        }
        memset_001258f8(s0, 0, 0x60);
        if (s1 != 0) {
            func_0022B900((s32 *)s1, f, s0);
        }
        s2[12] = (s32)s0;
        s2[3] |= 2;
        s2[1] |= 1;
        s2[0] = a0;
        *(f32 *)&s2[4] = f;
        s2[5] = -1;
        if (((s32 *)a0)[1] != 0) {
            s2[11] = build_render_node_from_source(((s32 *)a0)[1], f);
        }
        D_004706D4 -= 1;
        D_004706CC -= 0x50;
        D_004706D8 -= 1;
        D_004706D0 -= 1;
    }
    return (s32)s2;
}
