#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void FUN_002c04b0(void *arg0) {
    s32 *temp_s0;
    s32 temp_a0;
    s32 temp_a0_2;

    temp_s0 = (s32 *)((u8 *)arg0 + 0x30);
    temp_a0 = temp_s0[0];
    if (temp_a0 != 0) {
        release_file_request(temp_a0, 0);
    }
    temp_a0_2 = temp_s0[1];
    if (temp_a0_2 != 0) {
        release_pool_block(temp_a0_2);
    }
    retire_tcb_record(arg0);
}

