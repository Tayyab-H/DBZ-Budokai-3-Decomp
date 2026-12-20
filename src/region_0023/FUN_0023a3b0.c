/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_light.c;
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
extern s32 func_0021C3D0(s32);
extern s32 *func_0021C400(s32);
typedef struct LSub4 { f32 t; s32 f4; s32 f8; u8 pc[0x10]; s32 f1C; struct LObj4 *link; s32 f24; } LSub4;
typedef struct LObj4 { u8 p0[0x1C]; void *cb; u8 p1[0x10]; LSub4 sub; s32 f34; } LObj4;
extern f32 D_00470710;
extern void *D_00470570;
void func_00239DA0(char *self);
void func_0023A000(LSub4 *o, s32 a1);
extern void func_0023A000(LSub4 *, s32);
extern void func_0023A240(LObj4 *);
void func_0023A240(LObj4 *a0);
void FUN_0023a3b0(LObj4 *a0) {
    LSub4 *s0;
    s32 *p;
    s32 v;
    void *t;
    LObj4 *l;
    if (*(s32 *)((u8 *)D_00470570 + 0x88EC) == 0) {
        s0 = &a0->sub;
        p = func_0021C400(func_0021C3D0(*(s32 *)((u8 *)a0 + 0x34)));
        s0->t = s0->t + D_00470710;
        if (*p & 4) {
            v = p[3];
            if (v > 0x270F) {
                v = 0x270F;
            }
            s0->f8 = v;
        }
        if (!(s0->t < 7.0f)) {
            if (func_0023A240 == 0) {
                t = 0;
            } else {
                t = (void *)func_0023A240;
            }
            a0->cb = t;
            l = s0->link;
            if (func_00239DA0 == 0) {
                t = 0;
            } else {
                t = (void *)func_00239DA0;
            }
            l->cb = t;
            s0->t = 0.0f;
            func_0023A000(s0, 1);
            return;
        }
        func_0023A000(s0, 0);
    }
}
