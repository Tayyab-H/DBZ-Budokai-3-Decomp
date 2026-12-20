/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern s32 D_004704F8;
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_00470894;
s32 FUN_001a25a0(s32, s32, void *, s32, s32);
extern void func_00288870(s32);
void func_0028DDA0(void);
void func_0028DDF0(u8 *arg0);
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
void func_00288870(s32 arg0);
extern void func_0028DDF0(u8 *);
extern void func_0028C580(u8 *);
extern void *D_0047054C;
extern s32 D_00470558;
extern void *D_004708A0;
extern s32 func_001EF510(s32, s32);
extern void release_pool_block(void *);
s32 memcmp_001256a8(const void *, const void *, u32);
extern u8 D_004B4B40[];
extern void func_001EFDB0(void *, u8 *);
extern char D_0046B8F0[];
extern s32 D_00470870;
extern void func_001EF730(s32);
void func_0028BEB0(u8 *arg0);
extern s32 D_00470868;
extern u8 D_00470840[8];
extern char D_0046B9F8[];
extern void *allocate_pool_block(s32, s32, char *, s32);
extern void FUN_001ef880(void *, void *);
extern s32 D_00470048;
extern s32 D_00470874;
extern void func_0028D1E0(u8 *);
void FUN_0028b9b0(u8 *arg0) {
    s32 same;

    switch (D_004704F8) {
    case 2:
        if (D_00470558 == 0xD680) {
            break;
        }
        goto noread;
    case 3:
        goto noread;
    default:
        return;
    }
    D_004708A0 = D_0047054C;
    D_0047054C = NULL;
    if (func_001EF510((s32)D_004708A0, 0xD680) != 0) {
        release_pool_block(D_004708A0);
        D_004708A0 = NULL;
        goto noread;
    }
    if (D_00470874 != 0 && memcmp_001256a8((u8 *)D_004708A0 + 0x30, (void *)D_00470874, 0x24) != 0) {
        same = 0;
    } else {
        same = 1;
    }
    release_pool_block(D_004708A0);
    D_004708A0 = NULL;
    switch (D_00470048) {
    case 2:
        if (D_00470868 != 0) {
            goto save;
        }
        if (same) {
            func_00288870(0x15);
        } else {
            func_00288870(0x17);
        }
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028D1E0;
        D_00470854 = 1;
        break;
    case 5:
    case 4:
        if (D_00470868 != 0 || same) {
            goto save;
        }
        func_00288870(0x17);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028D1E0;
        D_00470854 = 1;
        break;
    case 8:
    case 9:
    case 10:
        if (same) {
            goto save;
        }
        func_00288870(0x2B);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028C580;
        D_00470854 = 1;
        break;
    }
    return;

save:
    if (D_00470048 == 4 || D_00470048 == 2) {
        D_004708A0 = allocate_pool_block(0xD680, 0, D_0046B9F8, 0x815);
        func_001EFDB0(D_004708A0, D_004B4B40);
        FUN_001ef880(D_004708A0, D_00470840);
        func_001EF730((s32)D_004708A0);
        D_00470870 = (s32)D_004708A0;
    }
    if (FUN_001a25a0(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0) {
        func_00288870(0x1C);
        MC_SETFUNC(arg0, func_0028C580);
    } else {
        func_00288870(0x1A);
        MC_SETFUNC(arg0, func_0028BEB0);
    }
    return;

noread:
    switch (D_00470048) {
    case 2:
    case 4:
    case 5:
        if (D_00470868 != 0) {
            goto save;
        }
        func_00288870(0x17);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028D1E0;
        D_00470854 = 1;
        break;
    case 8:
    case 9:
    case 10:
        func_00288870(0x2B);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028C580;
        D_00470854 = 1;
        break;
    default:
        func_00288870(0x18);
        MC_SETFUNC(arg0, func_0028DDF0);
        D_00470894 = (s32)func_0028DDA0;
        D_00470854 = 1;
        break;
    }
}
