#include "m2c_prelude.h"

M2C_UNK FUN_0029fe20();
M2C_UNK FUN_002a0060();
M2C_UNK FUN_002a02b0();
void * allocate_pool_block();
M2C_UNK memset_001258f8();
extern u8 D_0046EA58[];
extern void *D_004708CC;

void FUN_002a1430(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_s0;

    D_004708CC = allocate_pool_block(0x60, 0, &D_0046EA58, 0x99);
    memset_001258f8(D_004708CC, 0, 0x60);
    temp_s0 = D_004708CC;
    M2C_FIELD(temp_s0, s32 *, 0) = arg0;
    M2C_FIELD(temp_s0, s32 *, 4) = arg1;
    M2C_FIELD(temp_s0, s32 *, 8) = arg2;
    M2C_FIELD(temp_s0, s32 *, 0xC) = arg3;
    M2C_FIELD(temp_s0, s32 *, 0x10) = 0;
    if (M2C_FIELD(temp_s0, s32 *, 0) <= 0) {
        M2C_FIELD(temp_s0, s32 *, 0) = 1;
    }
    FUN_002a02b0();
    FUN_002a0060();
    FUN_0029fe20();
    M2C_FIELD(temp_s0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x34) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x38) = 0x3F800000;
    M2C_FIELD(temp_s0, s32 *, 0x1C) = -1;
    M2C_FIELD(temp_s0, s32 *, 0x20) = -1;
    M2C_FIELD(temp_s0, s32 *, 0x40) = -1;
}
