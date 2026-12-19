#include "m2c_prelude.h"

M2C_UNK FUN_0027e070();
M2C_UNK FUN_0027e120();
M2C_UNK FUN_002ebea0();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();
extern u8 *D_0047095C;

void FUN_002ec620(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a0_6;
    u8 *temp_s0;
    u8 *temp_s1;

    temp_s0 = D_0047095C;
    temp_s1 = M2C_FIELD(M2C_FIELD(temp_s0, u8 **, 8), u8 **, 0x30);
    temp_a0 = M2C_FIELD(temp_s1, s32 *, 8);
    if (temp_a0 != 0) {
        FUN_0027e120(temp_a0);
        FUN_0027e070();
    }
    FUN_002ebea0(temp_s1);
    temp_a0_2 = M2C_FIELD(temp_s1, s32 *, 0xC);
    if (temp_a0_2 != 0) {
        retire_tcb_record(temp_a0_2);
    }
    temp_a0_3 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_a0_3 != 0) {
        release_file_request(temp_a0_3, 0);
    }
    temp_a0_4 = M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_a0_4 != 0) {
        release_file_request(temp_a0_4, 0);
    }
    temp_a0_5 = M2C_FIELD(temp_s1, u8 **, 0);
    if (temp_a0_5 != NULL) {
        release_pool_block(temp_a0_5);
    }
    temp_a0_6 = M2C_FIELD(temp_s1, u8 **, 4);
    if (temp_a0_6 != NULL) {
        release_pool_block(temp_a0_6);
    }
    release_pool_block(temp_s1);
    retire_tcb_record(M2C_FIELD(temp_s0, s32 *, 8));
    release_pool_block(temp_s0);
    D_0047095C = NULL;
}
