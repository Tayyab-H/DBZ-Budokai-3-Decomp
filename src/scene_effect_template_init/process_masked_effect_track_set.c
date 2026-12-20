/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_2CF8F0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct LightEntry {
    f32 f0[4];
    char pad10[8];
    f32 f18;
    f32 f1C;
} LightEntry;
typedef struct LightObj {
    char pad0[4];
    s32 f4;
} LightObj;
extern LightEntry D_005C2100[][16];
extern s32 D_00470928;
extern u32 D_00470924;
extern void func_002CFEB0(LightObj *, s32, f32, LightEntry *);
void process_masked_effect_track_set(LightObj *o, LightEntry *e, f32 f) {
    s32 i;

    if (e == NULL) {
        e = D_005C2100[D_00470928];
    }
    for (i = 0; i < o->f4; i++) {
        if ((D_00470924 >> i) & 1) {
            func_002CFEB0(o, i, f, &e[i]);
        }
    }
}
