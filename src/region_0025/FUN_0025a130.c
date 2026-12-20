/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_25A130.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct ScrObj {
    char pad0[0x34];
    s32 f34;
    char pad38[4];
    f32 f3C;
    f32 f40;
    f32 f44;
    char pad48[4];
    u16 f4C[2];
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    char pad60[4];
    s16 f64;
} ScrObj;
typedef struct SysDF0 {
    char pad0[0xDF0];
    s16 fDF0;
} SysDF0;
extern ScrObj *D_0058D4F4[];
extern SysDF0 *D_0046FDFC;
extern void memset_001258f8(void *, s32, s32);
extern s32 func_0021C360();
typedef struct SubWork {
    s32 f0;
    void *f4;
} SubWork;
typedef struct ScrTask {
    char pad0[0x30];
    SubWork w;
} ScrTask;
typedef struct ResTbl {
    char pad0[0x14];
    void **f14;
    char pad18[4];
    void **f1C;
} ResTbl;
typedef struct SysE60 {
    char pad0[0xE60];
    void *fE60;
    char padE64[4];
    ResTbl *fE68;
} SysE60;
extern void *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;
extern void set_resource_translation_context(void *, s32);
extern ScrTask *register_tcb(void *, void *, s32, s32, s32, char *);
extern void *func_0022D860(void *, f32);
s32 FUN_0025a130(s32, s32);
extern char D_0046AEA0[];
extern char D_0046AEB0[];
extern void func_00255E10(void);
extern void func_00254B50(void);
extern void func_00254AC0(void);
typedef struct A1Work2 {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
    void *f10;
    void *f14;
    char pad18[0x18];
    void *f30;
    void *f34;
} A1Work2;
typedef struct A1Task2 {
    char pad0[0x30];
    A1Work2 w;
} A1Task2;
typedef struct A1Work {
    A1Task2 *f0;
    s32 f4;
    char pad8[4];
    f32 fC;
    char pad10[0x10];
    s16 f20[2];
} A1Work;
typedef struct A1Task {
    char pad0[0x30];
    A1Work w;
} A1Task;
s32 FUN_0025a130(s32 p0, s32 p1) {
    SysE60 *sys = (SysE60 *)D_0046FDFC;
    ScrObj **g = (ScrObj **)D_0058D4F4;
    A1Work *w;
    A1Work2 *w2;
    void *v;
    s32 n;
    s32 c;
    s32 k;

    if (g[0] != NULL) {
        return 0;
    }
    g[0] = (ScrObj *)register_tcb(func_00255E10, func_00254B50, 0x5410, 0x1000, 0x2000000, D_0046AEA0);
    w = &((A1Task *)g[0])->w;
    memset_001258f8(w, 0, 0x38);
    w->f0 = (A1Task2 *)register_tcb(func_00254AC0, NULL, 0x3A30, 0x1000, 0x2000008, D_0046AEB0);
    w2 = &w->f0->w;
    memset_001258f8(w2, 0, 0x38);
    w2->f0 = w;
    w->f4 = 0;
    w->fC = 100.0f;
    w->f20[0] = p0;
    w->f20[1] = p1;
    D_00470704 = v = sys->fE60;
    D_0047070C = n = 0x4000000;
    D_00470708 = 0;
    set_resource_translation_context(v, n);
    D_00470238 = 0;
    k = (func_0021C360(p0) & 1) + 0x18;
    w2->f4 = func_0022D860(sys->fE68->f14[k], 0.0f);
    w2->f8 = func_0022D860(sys->fE68->f14[0x36], 0.0f);
    w2->f14 = func_0022D860(sys->fE68->f14[0x3C], 0.0f);
    w2->fC = func_0022D860(sys->fE68->f14[0x38], 0.0f);
    w2->f10 = func_0022D860(sys->fE68->f14[0x3A], 0.0f);
    c = func_0021C460(p0);
    if (c == -1) {
        c = 2;
    }
    if (func_0021C360(p0) & 1) {
        k = c + 0x1D;
    } else {
        k = c + 0x1A;
    }
    w2->f30 = func_0022D860(sys->fE68->f14[k], 0.0f);
    c = func_0021C460(p1);
    if (c == -1) {
        c = 2;
    }
    k = (func_0021C360(p0) & 1) ? c + 0x20 : c + 0x23;
    w2->f34 = func_0022D860(sys->fE68->f14[k], 0.0f);
    return 1;
}
