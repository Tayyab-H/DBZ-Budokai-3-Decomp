/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2E8540.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern s32 D_005C9F6C[];
extern s32 D_005C9F60[];
extern s32 D_005C9F64[];
extern s32 D_004573C0[];
typedef struct Cur99 {
    char pad0[0x10];
    f32 f10;
} Cur99;
typedef struct Ent99 {
    char pad0[0xC];
    f32 fC;
    char pad10[4];
} Ent99;
s32 FUN_002e9900(void) {
    Cur99 *p = (Cur99 *)D_005C9F6C[0];
    Ent99 *e;
    s32 *row;
    s32 idx;
    f32 a;

    if (p == NULL) {
        return 1;
    }
    idx = D_005C9F60[0];
    a = p->f10;
    row = &D_004573C0[idx];
    e = (Ent99 *)(*row + D_005C9F64[0] * 16);
    if (a >= e->fC) {
        return 1;
    }
    return 0;
}
