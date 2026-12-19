#include "m2c_prelude.h"

M2C_UNK FUN_0029e450();
M2C_UNK release_pool_block();

void FUN_002b7180(u8 *arg0) {
    s32 *temp_s0;
    s32 temp_a0;

    temp_s0 = M2C_FIELD(arg0, s32 **, 0x30);
    temp_a0 = *temp_s0;
    if (temp_a0 != 0) {
        FUN_0029e450(temp_a0);
    }
    release_pool_block(temp_s0);
}
