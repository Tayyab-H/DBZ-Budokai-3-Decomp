#include "m2c_prelude.h"

M2C_UNK func_21BEA0();

void FUN_0021bea0(u8 *arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a0_11;
    s32 temp_a0_12;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_8;
    s32 temp_a0_9;
    u8 *temp_a0_10;
    u8 *temp_a0_13;
    u8 *temp_a0_14;
    u8 *temp_a0_15;
    u8 *temp_a0_3;
    u8 *temp_a0_6;
    u8 *temp_a0_7;
    u8 *temp_s0;
    u8 *temp_s0_2;
    u8 *temp_s3;
    u8 *temp_s3_2;
    u8 *temp_s3_3;
    u8 *temp_s3_4;

    temp_s0 = M2C_FIELD(arg0, u8 **, 0x2C);
    if (temp_s0 != NULL) {
        temp_s3 = M2C_FIELD(temp_s0, u8 **, 0x2C);
        if (temp_s3 != NULL) {
            temp_a0 = M2C_FIELD(temp_s3, s32 *, 0x2C);
            if (temp_a0 != 0) {
                func_21BEA0(temp_a0);
            }
            temp_a0_2 = M2C_FIELD(temp_s3, s32 *, 0x28);
            if (temp_a0_2 != 0) {
                func_21BEA0(temp_a0_2, arg1);
            }
            temp_a0_3 = M2C_FIELD(temp_s3, u8 **, 0x30);
            if (temp_a0_3 != NULL) {
                M2C_FIELD(temp_a0_3, s32 *, 4) = (s32) (M2C_FIELD(temp_a0_3, s32 *, 4) | arg1);
            }
        }
        temp_s3_2 = M2C_FIELD(temp_s0, u8 **, 0x28);
        if (temp_s3_2 != NULL) {
            temp_a0_4 = M2C_FIELD(temp_s3_2, s32 *, 0x2C);
            if (temp_a0_4 != 0) {
                func_21BEA0(temp_a0_4, arg1);
            }
            temp_a0_5 = M2C_FIELD(temp_s3_2, s32 *, 0x28);
            if (temp_a0_5 != 0) {
                func_21BEA0(temp_a0_5, arg1);
            }
            temp_a0_6 = M2C_FIELD(temp_s3_2, u8 **, 0x30);
            if (temp_a0_6 != NULL) {
                M2C_FIELD(temp_a0_6, s32 *, 4) = (s32) (M2C_FIELD(temp_a0_6, s32 *, 4) | arg1);
            }
        }
        temp_a0_7 = M2C_FIELD(temp_s0, u8 **, 0x30);
        if (temp_a0_7 != NULL) {
            M2C_FIELD(temp_a0_7, s32 *, 4) = (s32) (M2C_FIELD(temp_a0_7, s32 *, 4) | arg1);
        }
    }
    temp_s0_2 = M2C_FIELD(arg0, u8 **, 0x28);
    if (temp_s0_2 != NULL) {
        temp_s3_3 = M2C_FIELD(temp_s0_2, u8 **, 0x2C);
        if (temp_s3_3 != NULL) {
            temp_a0_8 = M2C_FIELD(temp_s3_3, s32 *, 0x2C);
            if (temp_a0_8 != 0) {
                func_21BEA0(temp_a0_8, arg1);
            }
            temp_a0_9 = M2C_FIELD(temp_s3_3, s32 *, 0x28);
            if (temp_a0_9 != 0) {
                func_21BEA0(temp_a0_9, arg1);
            }
            temp_a0_10 = M2C_FIELD(temp_s3_3, u8 **, 0x30);
            if (temp_a0_10 != NULL) {
                M2C_FIELD(temp_a0_10, s32 *, 4) = (s32) (M2C_FIELD(temp_a0_10, s32 *, 4) | arg1);
            }
        }
        temp_s3_4 = M2C_FIELD(temp_s0_2, u8 **, 0x28);
        if (temp_s3_4 != NULL) {
            temp_a0_11 = M2C_FIELD(temp_s3_4, s32 *, 0x2C);
            if (temp_a0_11 != 0) {
                func_21BEA0(temp_a0_11, arg1);
            }
            temp_a0_12 = M2C_FIELD(temp_s3_4, s32 *, 0x28);
            if (temp_a0_12 != 0) {
                func_21BEA0(temp_a0_12, arg1);
            }
            temp_a0_13 = M2C_FIELD(temp_s3_4, u8 **, 0x30);
            if (temp_a0_13 != NULL) {
                M2C_FIELD(temp_a0_13, s32 *, 4) = (s32) (M2C_FIELD(temp_a0_13, s32 *, 4) | arg1);
            }
        }
        temp_a0_14 = M2C_FIELD(temp_s0_2, u8 **, 0x30);
        if (temp_a0_14 != NULL) {
            M2C_FIELD(temp_a0_14, s32 *, 4) = (s32) (M2C_FIELD(temp_a0_14, s32 *, 4) | arg1);
        }
    }
    temp_a0_15 = M2C_FIELD(arg0, u8 **, 0x30);
    if (temp_a0_15 != NULL) {
        M2C_FIELD(temp_a0_15, s32 *, 4) = (s32) (M2C_FIELD(temp_a0_15, s32 *, 4) | arg1);
    }
}
