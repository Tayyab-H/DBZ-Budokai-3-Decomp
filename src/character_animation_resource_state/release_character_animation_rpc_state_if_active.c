#include "m2c_prelude.h"

M2C_UNK FUN_00144430();

void release_character_animation_rpc_state_if_active(u8 *arg0) {
    u8 *temp_s0;

    temp_s0 = arg0 + 0x1AA0;
    if (M2C_FIELD(arg0, s32 *, 0x1AA4) > 0) {
        FUN_00144430(temp_s0);
        M2C_FIELD(temp_s0, s32 *, 4) = 0;
    }
}
