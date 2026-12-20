/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern f32 D_004E0614[];
extern void FUN_00143f20(s32, s32, f32);
extern void FUN_00143d60(s32, s32, s32, s32);
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_00470858;
extern s32 D_00470894;
s32 FUN_001a2010(s32, s32, s32);
extern void func_002880B0(s32);
extern void func_00288870(s32);
void func_0028DDA0(void);
void func_0028DDB0(u8 *arg0);
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
#define MC_SE(n)                                  \
    FUN_00143f20(0, 0, D_004E0614[0]);      \
    if (!(D_004E0614[0] <= 0.0f)) {               \
        FUN_00143d60(0, 0, (n), 0);             \
    }
#if 0
void func_002880B0(s32 n);
#endif
void func_00288870(s32 arg0);
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
void func_00289210(u8 *arg0);
void func_00289380(u8 *arg0);
void FUN_00288bf0(u8 *arg0) {
    s32 pad;

    switch (D_004704F8) {
    case 2:
        switch (D_004704FC) {
        case 0:
            break;
        case -1:
        case -2:
            func_00288870(0x20);
            MC_SETFUNC(arg0, func_00289210);
            return;
        case -5:
        default:
            func_00288870(5);
            break;
        }
        break;
    case 3:
        MC_SETFUNC(arg0, func_00289380);
        return;
    }
    FUN_001a2010(D_0047084C, 0, 0);
    func_002880B0(D_00470854);
    if ((D_00492FCE[0] | D_00493086[0]) & 0x4000) {
        if (D_00470854 != 0) {
            MC_SE(5);
            return;
        }
        MC_SE(3);
        func_00288870(-1);
        MC_SETFUNC(arg0, func_0028DDB0);
        D_00470894 = (s32)func_0028DDA0;
        D_00470858 = 1;
        return;
    }
    pad = ((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50;
    switch (pad) {
    case 0x10:
    case 0x40:
        MC_SE(2);
        D_00470854 ^= 1;
        break;
    default:
        return;
    }
}
