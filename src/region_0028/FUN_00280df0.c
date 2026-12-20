/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_280730.c;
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
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Ac280 {
    char pad0[0x1C];
    void *f1C;
    char pad20[0x1C];
    s8 f3C;
    char pad3D;
    u16 f3E;
    s16 f40;
    f32 f44;
    s32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
} Ac280;
typedef struct Sub280 {
    char pad0[0xC];
    s8 fC;
    char padD[3];
    s16 f10;
    char padE[2];
    f32 f14;
} Sub280;
void func_00280C70(Ac280 *o);
void FUN_00280df0(Ac280 *o, s16 a) {
    Sub280 *q;

    *(f32 *)&o->f48 = 0.0f;
    o->f3E |= 2;
    q = (Sub280 *)((u8 *)o + 0x30);
    if (o->f40 != a) {
        q->fC = 0;
        q->f10 = a;
        q->f14 = 0.0f;
        o->f1C = (func_00280C70 == NULL) ? NULL : (void *)func_00280C70;
    }
}
