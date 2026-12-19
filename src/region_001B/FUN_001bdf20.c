#include "m2c_prelude.h"

M2C_UNK FUN_001c37f0();
M2C_UNK update_character_contact_query_state();

void FUN_001bdf20(u8 *arg0) {
    FUN_001c37f0(arg0, arg0 + 0xD0);
    update_character_contact_query_state(arg0, 0);
    if (M2C_FIELD(arg0, s8 *, 0x1FF9) == 0) {
        M2C_FIELD(arg0, f32 *, 0x44) = (f32) M2C_FIELD(arg0, f32 *, 0x1844);
    }
    if (M2C_FIELD(arg0, s16 *, 0xCB4) == 0) {
        M2C_FIELD(arg0, s32 *, 0x17BC) = 0x3E4CCCCD;
    }
}
