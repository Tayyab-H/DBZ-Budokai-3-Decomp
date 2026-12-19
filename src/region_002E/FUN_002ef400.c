#include "m2c_prelude.h"

M2C_UNK FUN_002ecfd0();
M2C_UNK FUN_002ee1c0();

void FUN_002ef400(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x30);
    FUN_002ee1c0(temp_s0);
    FUN_002ecfd0(temp_s0, 1);
}
