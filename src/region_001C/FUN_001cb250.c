#include "m2c_prelude.h"

u32 advance_pseudorandom_state();

s32 FUN_001cb250(void *arg0, void *arg1) {
    s32 temp_s0;
    u32 var_v0;

    temp_s0 = *M2C_FIELD(arg1, s32 **, 0x2C);
    if (temp_s0 > 0) {
        var_v0 = advance_pseudorandom_state(0x20) % (u32) temp_s0;
    } else {
        var_v0 = 0;
    }
    M2C_FIELD(arg1, u32 *, 0) = var_v0;
    return 1;
}
