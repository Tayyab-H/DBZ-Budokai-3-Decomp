#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00254100 (.L002541A8). */

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();

void FUN_00254100(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    u8 *temp_s0;
    u8 *temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, u8 **, 0xC);
    if (M2C_FIELD(temp_s0, s8 *, 0x14) != 0) {
        temp_a0 = M2C_FIELD(temp_s0, s32 *, 0x10);
        if (temp_a0 != 0) {
            release_file_work_reference(temp_a0);
        }
    } else {
        temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 0x10);
        if (temp_a0_2 != 0) {
            release_file_request(temp_a0_2, 0);
        }
    }
    release_pool_block(temp_s0);
    temp_s0_2 = M2C_FIELD(arg0, u8 **, 8);
    if (M2C_FIELD(temp_s0_2, s8 *, 0x14) != 0) {
        temp_a0_3 = M2C_FIELD(temp_s0_2, s32 *, 0x10);
        if (temp_a0_3 != 0) {
            release_file_work_reference(temp_a0_3);
        }
    } else {
        temp_a0_4 = M2C_FIELD(temp_s0_2, s32 *, 0x10);
        if (temp_a0_4 != 0) {
            release_file_request(temp_a0_4, 0);
        }
    }
    release_pool_block(temp_s0_2);
    release_pool_block(arg0);
}
