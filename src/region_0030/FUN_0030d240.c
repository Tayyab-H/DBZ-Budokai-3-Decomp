#include "m2c_prelude.h"

M2C_UNK FUN_002b5ef0();
M2C_UNK FUN_0030c0e0();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void FUN_0030d240(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x30);
    FUN_0030c0e0(temp_s0);
    release_pool_block(temp_s0);
    retire_tcb_record(arg0);
    FUN_002b5ef0();
}
