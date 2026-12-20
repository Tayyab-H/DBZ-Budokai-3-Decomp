/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2CD5F0.c;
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
extern u8 D_005C2074[];
extern u8 *D_00470570;
extern f32 D_00470154;
extern f32 func_00146E30(s32, s32);
extern u8 D_005C2068[];
s32 FUN_002cf2b0(u8 *s0) {
    f32 f20 = 1.0f;
    s32 k = *(s32 *)s0;
    u8 *p = D_005C2068 + k * 40;
    f32 f0;
    if (*(s32 *)p != 0) {
        f20 = 0.3f;
    } else {
        *(s32 *)p += 1;
    }
    k = *(s32 *)s0;
    *(s32 *)(D_005C2074 + k * 40) = 0;
    *(s32 *)(s0 + 8) = 3;
    *(s32 *)(s0 + 0xC) = 0;
    *(s32 *)(s0 + 0x10) = 0;
    f0 = func_00146E30(*(s32 *)(D_00470570 + 0x264), *(s32 *)(s0 + 4));
    f0 = D_00470154 / f0;
    f0 = (f0 > 1.0f) ? 1.0f : f0;
    *(f32 *)(s0 + 0x14) = f20 * f0;
    return 1;
}
