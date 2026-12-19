#include "m2c_prelude.h"

s32 * FUN_0021c620();
M2C_UNK FUN_00259d90();
s32 find_character_animation_scale_key_index();

void FUN_00225ca0(s32 *arg0) {
    s32 *temp_v0;

    temp_v0 = FUN_0021c620(*arg0);
    *temp_v0 &= ~0x2000;
    FUN_00259d90(find_character_animation_scale_key_index(*arg0), 2);
}
