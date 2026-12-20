/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_301530.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern u8 *D_00470974;
extern void func_0029DD30(s32, f32);
extern void FUN_001f0810(s32, s32);
void *memcpy_00125740(void *, const void *, u32);
extern u8 D_005CFE00[];
extern u16 D_00492FCE[];
extern u16 D_00493086[];
void FUN_00301700(u8 *t) {
    s32 i;
    s32 pad;
    s32 *cnt;

    for (i = 0; i < 2; i++) {
        func_0029DD30(*(s32 *)(D_00470974 + i * 4 + 0x74), 1.0f);
    }
    *(s32 *)(D_00470974 + 0x174) += 1;
    pad = 0;
    switch (*(s32 *)(D_00470974 + 0x60)) {
    case 1:
        pad = D_00492FCE[0];
        break;
    case 2:
        pad = D_00493086[0];
        break;
    case 3:
        pad = D_00492FCE[0] | D_00493086[0];
        break;
    }
    cnt = (s32 *)(t + 0x30);
    if (*cnt == 0 && (pad & 0x4008)) {
        memcpy_00125740(D_005CFE00, D_00470974 + 0x2EC, 0x280);
        FUN_001f0810(-1, 0);
        *cnt += 1;
    }
}
