#include "m2c_prelude.h"

s32 sceMcGetInfo(s32,s32,void *,void *,void *);
extern s32 D_004704E8;
extern s32 D_004704EC;
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern s32 D_00470500;
extern s32 D_00470504;
extern s32 D_00470508;
extern void (*D_0047055C)(s32, s32, s32, s32);
extern void (*D_00470560)(s32, s32, s32, s32);
extern s32 D_00492C00[];
extern s32 D_00492C04[];
extern s32 D_00492C08[];
extern s32 D_00492C0C[];
extern u8 D_00492E40[];

void FUN_001a26d0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_t1;
    s32 first_type;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_s0;

    /* Flowgraph is not reducible, falling back to gotos-only mode. */
    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    if (*(s32 *)(D_00492E40 + (u32)D_004704E8*64u + (u32)D_004704EC*16u) == 2) {
        goto block_2;
    }
    var_a1 = -0xB;
block_2:
    if (D_00470500 == 0) {
        goto block_19;
    }
    temp_s0 = D_00492E40 + (u32)D_004704E8*64u + (u32)D_004704EC*16u;
    D_00492C00[D_00470508*4] = M2C_FIELD(temp_s0, s32 *, 0);
    D_00492C08[D_00470508*4] = M2C_FIELD(temp_s0, s32 *, 8);
    D_00492C04[D_00470508*4] = M2C_FIELD(temp_s0, s32 *, 4);
    D_00492C0C[D_00470508*4] = var_a1;
    if (D_00470508 >= 0x14) {
        goto block_6;
    }
block_4:
    if (sceMcGetInfo(D_004704E8, D_004704EC, temp_s0, temp_s0 + 8, temp_s0 + 4) != 0) {
        goto block_6;
    }
    D_00470508 += 1;
    D_004704F0 = 1;
    D_004704F4 = 1;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = FUN_001a26d0;
    return;
block_6:
    first_type = (*D_00492C00);
    var_a3 = (*D_00492C08);
    var_a2 = (*D_00492C04);
    var_a1 = (*D_00492C0C);
    var_t1 = 1;
    goto loop_17;
block_8:
    temp_a0 = (u8 *)D_00492C00 + var_t1*16;
    if (M2C_FIELD(temp_a0, s32 *, 0xC) != var_a1) {
        goto block_12;
    }
    if (M2C_FIELD(temp_a0, s32 *, 0) != first_type) {
        goto block_12;
    }
    if (M2C_FIELD(temp_a0, s32 *, 4) != var_a2) {
        goto block_12;
    }
    if (M2C_FIELD(temp_a0, s32 *, 8) == var_a3) {
        goto block_16;
    }
block_12:
    D_00470504 += 1;
    if (D_00470504 >= 3) {
        goto block_14;
    }
    D_00470508 = 0;
    goto block_4;
block_14:
    temp_a0_2 = (u8 *)D_00492C00 + D_00470508*16;
    M2C_FIELD(temp_s0, s32 *, 0) = (s32) M2C_FIELD(temp_a0_2, s32 *, 0);
    M2C_FIELD(temp_s0, s32 *, 4) = (s32) M2C_FIELD(temp_a0_2, s32 *, 4);
    M2C_FIELD(temp_s0, s32 *, 8) = (s32) M2C_FIELD(temp_a0_2, s32 *, 8);
    M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) M2C_FIELD(temp_a0_2, s32 *, 0xC);
    var_a1 = D_00492C0C[D_00470508*4];
    goto block_19;
block_16:
    var_t1 += 1;
loop_17:
    if (var_t1 < 0x15) {
        goto block_8;
    }
block_19:
    D_00470504 = 0;
    D_00470508 = 0;
    D_004704F8 = 2;
    D_004704FC = var_a1;
    if (var_a1 <= -2) {
        goto block_23;
    }
    if (D_00470560 == NULL) {
        goto block_23;
    }
    D_00470560(arg0, var_a1, var_a2, var_a3);
    return;
block_23:
    D_00470560 = NULL;
    return;
}
