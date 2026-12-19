#include "m2c_prelude.h"

M2C_UNK FUN_00259d90();
s32 find_character_animation_scale_key_index();

void FUN_002255a0(s32 *arg0) {
    s32 temp_a0;

    temp_a0 = *arg0;
    if (temp_a0 == -1) {
        FUN_00259d90(0, 1);
        FUN_00259d90(1, 1);
        return;
    }
    FUN_00259d90(find_character_animation_scale_key_index(temp_a0), 1);
}
