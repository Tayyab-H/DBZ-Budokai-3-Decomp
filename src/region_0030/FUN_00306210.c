#include "m2c_prelude.h"

s32 FUN_00305830();
u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
M2C_UNK retire_tcb_record();
extern M2C_UNK D_0046F9C8[];
extern u8 *D_0047097C;
extern s8 D_00511450[];

void FUN_00306210(void) {
    s32 temp_a0;
    u8 *temp_s0;

    D_0047097C = allocate_pool_block(0x164, 0, &(*D_0046F9C8), 0x34B);
    memset_001258f8(D_0047097C, 0, 0x164);
    temp_s0 = D_0047097C;
    M2C_FIELD(temp_s0, s32 *, 8) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x14) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x18) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x20) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xC) = FUN_00305830((*D_00511450));
    M2C_FIELD(temp_s0, s32 *, 0xD4) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xD8) = 0;
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0 != 0) {
        retire_tcb_record(temp_a0);
        M2C_FIELD(temp_s0, s32 *, 0) = 0;
    }
}
