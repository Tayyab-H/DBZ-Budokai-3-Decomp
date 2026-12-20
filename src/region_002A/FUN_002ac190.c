/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/scr_func.c;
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
#ifndef BATTLE_SCRIPT_H
#define BATTLE_SCRIPT_H
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
#endif
#endif
extern f32 D_00495718[];
extern f32 D_00495758[];
s32 FUN_002ac190(s32 *a0, s32 *a1) {
    f32 *uv = (f32 *)(*(u8 **)((u8 *)a1 + 0x38) + 0x70);
    f32 u;
    f32 v;

    if (a0[15] == 0) {
        a0[4] = 0;
        return 1;
    }
    u = uv[0];
    v = uv[1];
    if (((s32 *)a0[0])[3] != 3) {
        u += uv[2];
        v += uv[3];
        while (u < 0.0f) {
            u += 1.0f;
        }
        while (u >= 1.0f) {
            u -= 1.0f;
        }
        while (v < 0.0f) {
            v += 1.0f;
        }
        while (v >= 1.0f) {
            v -= 1.0f;
        }
        uv[0] = u;
        uv[1] = v;
        if (a0[15] > 0) {
            a0[15]--;
        }
    }
    D_00495718[0] = u;
    D_00495758[0] = v;
    D_00495718[1] = u;
    D_00495758[1] = v;
    D_00495718[2] = u;
    D_00495718[3] = u;
    D_00495758[2] = v;
    D_00495758[3] = v;
    return 3;
}
