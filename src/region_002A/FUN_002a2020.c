#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK release_file_work_reference();
extern M2C_UNK D_005AB3C0[];
extern s32 D_005AB490[];
extern s32 D_005AB494[];
extern s32 D_005AB498[];
extern s32 D_005AB49C[];
extern s16 D_005AB4B8[];
extern s16 D_005AB4BE[];
extern s16 D_005AB508[];
extern s16 D_005AB50E[];
extern s16 D_005AB558[];
extern s16 D_005AB55E[];
extern s16 D_005AB5A8[];
extern s16 D_005AB5AE[];
extern s16 D_005AB5E6[];

void FUN_002a2020(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    s32 temp_a0;
    s32 var_a1;
    u8 *temp_a3;
    u8 *temp_a3_2;
    u8 *temp_s0;

    var_a1 = arg1;
    if (var_a1 >= 0) {
        if (var_a1 >= 2) {
            goto block_3;
        }
    } else {
block_3:
        var_a1 = 0;
    }
    temp_s0 = (u8 *) D_005AB3C0 + (arg0 * 0x68) + (var_a1 * 0x34);
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0 != 0) {
        release_file_work_reference(temp_a0, var_a1, arg0 * 0xC);
        M2C_FIELD(temp_s0, s32 *, 0) = 0;
    }
    M2C_FIELD(temp_s0, s32 *, 0) = arg2;
    M2C_FIELD(temp_s0, u8 **, 4) = arg3;
    temp_a3 = M2C_FIELD(temp_s0, u8 **, 4);
    M2C_FIELD(temp_s0, s32 **, 8) = (s32 *) (temp_a3 + M2C_FIELD(temp_a3, s8 *, 4));
    temp_a3_2 = M2C_FIELD(temp_s0, u8 **, 4);
    M2C_FIELD(temp_s0, u8 **, 0xC) = (u8 *) (temp_a3_2 + M2C_FIELD(temp_a3_2, s8 *, 8));
    M2C_FIELD(temp_s0, s32 *, 0x10) = (s32) *M2C_FIELD(temp_s0, s32 **, 8);
    M2C_FIELD(temp_s0, u8 **, 0x14) = (u8 *) M2C_FIELD(temp_s0, u8 **, 0xC);
    M2C_FIELD(temp_s0, u8 **, 0x18) = (u8 *) (M2C_FIELD(temp_s0, u8 **, 0xC) + 0x98);
    M2C_FIELD(temp_s0, u8 **, 0x1C) = (u8 *) (M2C_FIELD(temp_s0, u8 **, 0xC) + 0x130);
    M2C_FIELD(temp_s0, u8 **, 0x20) = (u8 *) (M2C_FIELD(temp_s0, u8 **, 0xC) + 0x1C8);
    M2C_FIELD(temp_s0, u8 **, 0x24) = (u8 *) (M2C_FIELD(temp_s0, u8 **, 0xC) + 0x260);
    M2C_FIELD(temp_s0, u8 **, 0x28) = (u8 *) (M2C_FIELD(temp_s0, u8 **, 0xC) + 0x2F8);
    M2C_FIELD(temp_s0, u8 **, 0x2C) = (u8 *) (M2C_FIELD(temp_s0, u8 **, 0xC) + 0x390);
    M2C_FIELD(temp_s0, u8 **, 0x30) = (u8 *) (M2C_FIELD(temp_s0, u8 **, 0xC) + 0x428);
    (*D_005AB49C) = 0x3F800000;
    (*D_005AB490) = 0;
    (*D_005AB494) = 0;
    (*D_005AB498) = 0;
    memset_001258f8(&(*D_005AB490), 0, 0x180, temp_a3_2);
    (*D_005AB5E6) = -1;
    (*D_005AB4B8) = 8;
    (*D_005AB4BE) = 1;
    (*D_005AB508) = 8;
    (*D_005AB50E) = 1;
    (*D_005AB558) = 8;
    (*D_005AB5A8) = 8;
    (*D_005AB55E) = 1;
    (*D_005AB5AE) = 1;
}
