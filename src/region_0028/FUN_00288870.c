/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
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
extern void FUN_00288870(s32);
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
extern s32 D_00470888;
extern f32 D_005AA540[];
extern void *D_00470890;
extern f32 D_00470884;
extern void func_0028DE30(u8 *);
extern s32 func_0028D810();
extern void func_0028DEA0(u8 *);
void FUN_00288870(s32 arg0) {
    D_00470888 = arg0;
    if (arg0 != -1) {
        switch (arg0) {
        case 9:
        case 0xE:
        case 0x13:
        case 0x1C:
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x18:
            D_005AA540[0] = 0.75f;
            D_005AA540[1] = 0.25f;
            D_005AA540[2] = 0.25f;
            D_005AA540[3] = 0.5f;
            break;
        default:
            D_005AA540[0] = 0.0f;
            D_005AA540[1] = 0.75f;
            D_005AA540[2] = 0.25f;
            D_005AA540[3] = 0.5f;
            break;
        }
    }
    if (arg0 < 0) {
        { McTask *t = D_00470890; MC_SETFUNC(t, func_0028DE30); }
    } else if (D_00470884 == 1.0f) {
        { McTask *t = D_00470890; MC_SETFUNC(t, func_0028D810); }
    } else {
        { McTask *t = D_00470890; MC_SETFUNC(t, func_0028DEA0); }
    }
}
