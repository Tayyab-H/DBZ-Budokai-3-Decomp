#include "m2c_prelude.h"

M2C_UNK FUN_00248910();
M2C_UNK configure_character_animation_event();

void FUN_00246d50(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xB9C) == 0x20) {
        FUN_00248910(0xE, arg0);
        configure_character_animation_event(arg0, M2C_FIELD(arg0, s32 *, 0x1350) + 2, 0x32);
    }
}
