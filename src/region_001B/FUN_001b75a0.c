#include "m2c_prelude.h"

M2C_UNK update_character_contact_query_state();

void FUN_001b75a0(u8 *arg0) {
    f32 var_f0;

    update_character_contact_query_state(arg0, 0);
    if (M2C_FIELD(arg0, s8 *, 0x1FF9) == 0) {
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x1844);
    }
    if (M2C_FIELD(arg0, f32 *, 0xCB8) < 3.0f) {
        var_f0 = 0.4f;
    } else {
        var_f0 = 0.0f;
    }
    M2C_FIELD(arg0, f32 *, 0x17BC) = var_f0;
}
