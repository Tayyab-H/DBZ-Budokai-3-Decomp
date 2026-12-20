/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_301530.c;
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
extern u8 *D_00470974;
extern void func_0029DD30(s32, f32);
extern s32 func_0029E7F0(s32);
extern void func_0029E610(s32);
extern void func_0029E120(s32, s32, s32, f32, f32);
extern s8 D_005CA030[];
extern s16 D_0046B560[];
extern f32 D_004E0614[];
extern void FUN_00143f20(s32, s32, f32);
extern void FUN_00143d60(s32, s32, s32, s32);
void func_00300F70(u8 *t);
void func_00301700(u8 *t);
void FUN_00301820(u8 *t) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (func_0029E7F0(*(s32 *)(D_00470974 + i * 4 + 0x74)) == 0) {
            return;
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            func_0029E610(*(s32 *)(D_00470974 + j * 4 + 0x74));
            func_0029E120(*(s32 *)(D_00470974 + j * 4 + 0x74),
                          D_0046B560[*(s16 *)(D_00470974 + D_005CA030[0x6050 + j] * 0x14 + 0x2F4)], 1, 1.0f, 0.0f);
            func_0029DD30(*(s32 *)(D_00470974 + j * 4 + 0x74), 1.0f);
        }
    }
    {
        u8 *m = *(u8 **)(D_00470974 + 0x40);
        *(void **)(m + 0x1C) = (func_00300F70 == NULL) ? NULL : (void *)func_00300F70;
    }
    *(void **)(t + 0x1C) = (func_00301700 == NULL) ? NULL : (void *)func_00301700;
    FUN_00143f20(1, 0, D_004E0614[0]);
    if (!(D_004E0614[0] <= 0.0f)) {
        FUN_00143d60(1, 0, 5, 0);
    }
}
