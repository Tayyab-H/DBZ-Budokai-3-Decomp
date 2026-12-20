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
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_0047084C;
extern s32 D_00470854;
extern s32 D_00470858;
extern s32 D_00470894;
extern s32 D_00470898;
s32 FUN_001a25a0(s32, s32, void *, s32, s32);
void func_0028BDB0(u8 *arg0);
extern void func_00288870(s32);
void func_0028DDF0(u8 *arg0);
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
void func_00288870(s32 arg0);
extern void func_0028DDF0(u8 *);
extern void func_0028C580(u8 *);
void func_002889C0(u8 *arg0, u8 *arg1, s32 arg2);
s32 func_00288AF0(u8 *arg0, s32 arg1, char *arg2);
extern u8 D_005AA3C0[];
typedef struct McDateTime {
    u8 resv2;
    u8 sec;
    u8 min;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} McDateTime;
typedef struct McName {
    u8 name[32];
} McName;
typedef struct McDirEnt {
    McDateTime create;
    McDateTime modify;
    u32 size;
    u16 attr;
    u16 resv1;
    u32 resv2;
    u32 pdaAplNo;
    McName name;
} McDirEnt;
extern McDirEnt D_005AA380;
extern char D_0046B8F0[];
s32 FUN_001a2370(s32, s32, char *, void *, McDirEnt *, u32);
s32 FUN_001a2150(s32, s32, char *, u8 *, s32);
extern s32 D_00470870;
extern s32 func_00288AF0(u8 *, s32, char *);
void func_0028BEB0(u8 *arg0);
void func_0028AD20(u8 *arg0);
extern char D_0046B9E0[];
void func_0028AE60(u8 *arg0);
extern s32 D_00470868;
extern s32 D_00470048;
extern void func_0028D1E0(u8 *);
void func_0028B9B0(u8 *arg0);
extern char D_0046BA10[];
void func_0028C580(u8 *arg0);
void func_0028C730(void);
void FUN_0028c740(u8 *arg0) {
    McDirEnt *ent;

    switch (D_004704F8) {
    case 2:
    case 3:
        break;
    default:
        return;
    }

    ent = (McDirEnt *)func_00288AF0(D_005AA3C0, D_004704FC, NULL);
    if (ent != NULL) {
        D_005AA380.create = ent->create;
        D_005AA380.modify = ent->modify;
        D_005AA380.size = ent->size;
        D_005AA380.attr = ent->attr;
        D_005AA380.resv1 = ent->resv1;
        D_005AA380.resv2 = ent->resv2;
        D_005AA380.pdaAplNo = ent->pdaAplNo;
        D_005AA380.name = ent->name;

        switch (D_00470048) {
        case 0:
            if (D_00470868 != 0) {
                goto create;
            }
            func_00288870(0x14);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_0028D1E0;
            D_00470854 = 1;
            break;
        case 2:
        case 4:
        case 5:
            if (FUN_001a2370(D_0047084C, 0, D_0046B8F0, NULL, &D_005AA380, 0) != 0) {
                if (D_00470868 != 0) {
                    goto create;
                }
                func_00288870(0x18);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470858 = 3;
                D_00470894 = (s32)func_0028C730;
                D_00470854 = 1;
            } else {
                MC_SETFUNC(arg0, func_0028B9B0);
            }
            break;
        case 8:
        case 9:
        case 10:
            if (FUN_001a2370(D_0047084C, 0, D_0046B8F0, NULL, &D_005AA380, 0) != 0) {
                func_00288870(0x2B);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470894 = (s32)func_0028C580;
            } else {
                MC_SETFUNC(arg0, func_0028B9B0);
            }
            break;
        }
    } else {
        switch (D_004704FC) {
        case -2:
        case -4:
        case -5:
        case -6:
        case 0:
            switch (D_00470048) {
            case 8:
            case 9:
            case 10:
                func_00288870(7);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470894 = (s32)func_0028C580;
                break;
            default:
                func_002889C0(arg0, D_005AA3C0, D_004704FC);
                break;
            }
            break;
        default:
            if (D_004704FC < -10) {
                goto broken;
            }
            if (D_00470868 != 0) {
                func_002889C0(arg0, D_005AA3C0, D_004704FC);
            } else {
                func_00288870(0x16);
                MC_SETFUNC(arg0, func_0028DDF0);
                D_00470854 = 1;
                D_00470894 = (s32)func_0028D1E0;
            }
            break;
        }
    }
    return;

create:
    switch (D_00470048) {
    case 0:
        func_00288870(0x11);
        if (FUN_001a2150(D_0047084C, 0, D_0046BA10, D_005AA3C0, 6) == 0) {
            MC_SETFUNC(arg0, func_0028AE60);
            return;
        }
        if (FUN_001a2150(D_0047084C, 0, D_0046B9E0, D_005AA3C0, 6) == 0) {
            MC_SETFUNC(arg0, func_0028AD20);
            return;
        }
    case 2:
    case 4:
    case 5:
    default:
        if (FUN_001a25a0(D_0047084C, 0, D_0046B8F0, D_00470870, 0xD680) != 0) {
            MC_SETFUNC(arg0, func_0028BDB0);
            D_00470898 = 0;
        } else {
            func_00288870(0x11);
            MC_SETFUNC(arg0, func_0028DDF0);
            D_00470894 = (s32)func_0028BEB0;
        }
        break;
    }
    return;

broken:
    func_00288870(4);
    MC_SETFUNC(arg0, func_0028DDF0);
    D_00470858 = 3;
    D_00470894 = (s32)func_0028C580;
}
