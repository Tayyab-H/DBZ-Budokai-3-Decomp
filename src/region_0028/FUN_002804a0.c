#include "m2c_prelude.h"

M2C_UNK FUN_0027e070();
M2C_UNK FUN_0027e880();
M2C_UNK FUN_0028df20();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *D_00470818;

void FUN_002804a0(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_5;
    s32 temp_a0_6;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;

    temp_s0 = D_00470818;
    temp_v0 = M2C_FIELD(temp_s0, u8 **, 0x14);
    if (temp_v0 != NULL) {
        temp_s1 = M2C_FIELD(temp_v0, u8 **, 0x38);
        FUN_0027e880(temp_s1);
        release_pool_block(temp_s1);
        retire_tcb_record(M2C_FIELD(temp_s0, s32 *, 0x14));
    }
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0x10);
    if (temp_a0 != 0) {
        retire_tcb_record(temp_a0);
    }
    temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 0x18);
    if (temp_a0_2 != 0) {
        retire_tcb_record(temp_a0_2);
    }
    temp_a0_3 = M2C_FIELD(temp_s0, u8 **, 8);
    if (temp_a0_3 != NULL) {
        release_pool_block(temp_a0_3);
    }
    temp_a0_4 = M2C_FIELD(temp_s0, u8 **, 0xC);
    if (temp_a0_4 != NULL) {
        release_pool_block(temp_a0_4);
    }
    temp_a0_5 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0_5 != 0) {
        release_file_request(temp_a0_5, 0);
    }
    temp_a0_6 = M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_a0_6 != 0) {
        release_file_request(temp_a0_6, 0);
    }
    release_pool_block(temp_s0);
    D_00470818 = NULL;
    FUN_0027e070();
    FUN_0027e070();
    FUN_0028df20();
}
