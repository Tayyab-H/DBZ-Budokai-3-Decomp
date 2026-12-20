/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern s32 D_004704F8;
extern s32 D_0047084C;
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
extern s32 D_00470838;
extern void *D_0047054C;
extern s32 D_00470558;
extern void *D_004708A0;
extern s32 func_001EF510(s32, s32);
extern void release_pool_block(void *);
s32 memcmp_001256a8(const void *, const void *, u32);
extern char D_004B4BC0[];
extern u8 D_004B4B40[];
extern void func_001EFDB0(void *, u8 *);
void func_00289DF0(u8 *arg0);
typedef struct McQword {
    s32 w[4];
} __attribute__((aligned(16))) McQword;
typedef struct McSave_F3 {
    f32 x;
    f32 y;
    f32 z;
} McSave_F3;
typedef struct McSave_B3 {
    u8 v[3];
} McSave_B3;
typedef struct McSave_0 {
    s8 v[0x8];
} McSave_0;
typedef struct McSave_10 {
    s8 v[0x10];
} McSave_10;
typedef struct McSave_20 {
    s8 v[0x10];
} McSave_20;
typedef struct McSave_68 {
    s8 v[0x14];
} McSave_68;
typedef struct McSave_A6 {
    s16 v[0x318];
} McSave_A6;
typedef struct McSave_6D8 {
    s32 v[0x72];
} McSave_6D8;
typedef struct McSave_8A0 {
    s16 v[0x216];
} McSave_8A0;
typedef struct McSave_CCC {
    s8 v[0xC];
} McSave_CCC;
typedef struct McSave_CD8 {
    s32 v[0x20];
} McSave_CD8;
typedef struct McSave_D60 {
    McQword v[0xC6B];
} McSave_D60;
typedef struct McSave_D41D {
    s8 v[0x260];
} McSave_D41D;
typedef struct McSave {
    McSave_0 f0;
    s32 f8;
    s32 fC;
    McSave_10 f10;
    McSave_20 f20;
    McQword f30;
    McQword f40;
    s32 f50;
    McSave_F3 f54;
    s16 f60;
    s16 f62;
    s16 f64;
    s16 f66;
    McSave_68 f68;
    s16 f7C;
    s16 f7E;
    s16 f80;
    s16 f82;
    s8 f84;
    s8 f85;
    u8 f86;
    u8 f87;
    u8 f88;
    s8 f89;
    s8 f8A;
    s8 f8B;
    s8 f8C;
    McSave_B3 f8D;
    s64 f90;
    s32 f98;
    s32 f9C;
    s8 fA0;
    McSave_B3 fA1;
    u16 fA4;
    McSave_A6 fA6;
    McSave_6D8 f6D8;
    McSave_8A0 f8A0;
    McSave_CCC fCCC;
    McSave_CD8 fCD8;
    McSave_D60 fD60;
    s64 fD410;
    s32 fD418;
    s8 fD41C;
    McSave_D41D fD41D;
} McSave;
extern McSave D_0058F680[];
void FUN_002893f0(u8 *arg0) {
    s32 *st;
    McSave *dst;
    McSave *src;

    switch (D_004704F8) {
    case 2:
        st = &((s32 *)&D_00470838)[D_0047084C];
        if (*st & 0x8000) {
            release_pool_block(D_0047054C);
            D_0047054C = NULL;
        } else if (D_00470558 != 0xD680) {
            *st = 5;
        } else {
            D_004708A0 = D_0047054C;
            D_0047054C = NULL;
            if (func_001EF510((s32)D_004708A0, 0xD680) != 0) {
                release_pool_block(D_004708A0);
                D_004708A0 = NULL;
                ((s32 *)&D_00470838)[D_0047084C] = 5;
            } else {
                if (memcmp_001256a8(D_004B4BC0, (u8 *)D_004708A0 + 0x30, 0x24) == 0) {
                    func_001EFDB0(D_004708A0, D_004B4B40);
                }
                src = (McSave *)D_004708A0;
                dst = &D_0058F680[D_0047084C];
                dst->f0 = src->f0;
                dst->f8 = src->f8;
                dst->fC = src->fC;
                dst->f10 = src->f10;
                dst->f20 = src->f20;
                dst->f30 = src->f30;
                dst->f40 = src->f40;
                dst->f50 = src->f50;
                dst->f54 = src->f54;
                dst->f60 = src->f60;
                dst->f62 = src->f62;
                dst->f64 = src->f64;
                dst->f66 = src->f66;
                dst->f68 = src->f68;
                dst->f7C = src->f7C;
                dst->f7E = src->f7E;
                dst->f80 = src->f80;
                dst->f82 = src->f82;
                dst->f84 = src->f84;
                dst->f85 = src->f85;
                dst->f86 = src->f86;
                dst->f87 = src->f87;
                dst->f88 = src->f88;
                dst->f89 = src->f89;
                dst->f8A = src->f8A;
                dst->f8B = src->f8B;
                dst->f8C = src->f8C;
                dst->f8D = src->f8D;
                dst->f90 = src->f90;
                dst->f98 = src->f98;
                dst->f9C = src->f9C;
                dst->fA0 = src->fA0;
                dst->fA1 = src->fA1;
                dst->fA4 = src->fA4;
                dst->fA6 = src->fA6;
                dst->f6D8 = src->f6D8;
                dst->f8A0 = src->f8A0;
                dst->fCCC = src->fCCC;
                dst->fCD8 = src->fCD8;
                dst->fD60 = src->fD60;
                dst->fD410 = src->fD410;
                dst->fD418 = src->fD418;
                dst->fD41C = src->fD41C;
                dst->fD41D = src->fD41D;
                D_004708A0 = NULL;
                ((s32 *)&D_00470838)[D_0047084C] = 4;
            }
        }
        break;
    case 3:
        st = &((s32 *)&D_00470838)[D_0047084C];
        if (!(*st & 0x8000)) {
            *st = 5;
        }
        break;
    default:
        return;
    }
    D_0047084C ^= 1;
    MC_SETFUNC(arg0, func_00289DF0);
}
