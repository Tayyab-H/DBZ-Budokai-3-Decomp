#include "m2c_prelude.h"

M2C_UNK FUN_0023a560();
M2C_UNK FUN_0023a5f0();
s32 find_character_animation_scale_key_index();

void FUN_002254c0(s32 *arg0) {
    if (find_character_animation_scale_key_index(*arg0) & 1) {
        FUN_0023a5f0(0x1D);
        FUN_0023a560(0x1D, arg0);
        return;
    }
    FUN_0023a5f0(0x1B);
    FUN_0023a560(0x1B, arg0);
}
