/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/skill_cmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
#endif
s32 FUN_00253600(u8 *arg0, s32 arg1) {
    s32 var_a3_2;
    s16 *var_a2;
    s32 *var_t0;
    s32 var_a3;
    s32 temp_a2;
    s32 var_v0;
    s8 temp_a0_2;
    u8 *temp_a0;
    u8 *temp_v1;
    u8 *temp_v1_2;

    temp_a0 = *(u8 **)((u8 *)arg0 + 8);
    var_v0 = 0;
    temp_v1 = *(u8 **)((u8 *)temp_a0 + 8);
    temp_a2 = *(s32 *)((u8 *)temp_v1 + 4);
    var_t0 = *(s32 **)((u8 *)temp_v1 + 8);
    var_a3 = 0;
    if (0 < temp_a2) {
loop_1:
        if (*var_t0 != arg1) {
            goto block_3;
        }
        var_v0 += 1;
block_3:
        var_a3 += 1;
        var_t0 += 4;
        if (var_a3 < temp_a2) {
            goto loop_1;
        }
    }
block_4:
    if (var_v0 != 0) {
        goto block_11;
    }
    temp_v1_2 = *(u8 **)((u8 *)temp_a0 + 0);
    temp_a0_2 = *(s8 *)((u8 *)temp_v1_2 + 0xD);
    var_a3_2 = 0;
    if (0 < temp_a0_2) {
        var_a2 = *(s16 **)((u8 *)temp_v1_2 + 8);
loop_7:
        if (arg1 != *var_a2) {
            goto block_10;
        }
        return 1;
block_10:
        var_a3_2 += 1;
        var_a2 += 1;
        if (var_a3_2 < temp_a0_2) {
            goto loop_7;
        }
    }
block_11:
    return var_v0;
}
