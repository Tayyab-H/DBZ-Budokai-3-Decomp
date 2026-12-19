#include "m2c_prelude.h"

M2C_UNK reset_character_animation_playback();

void FUN_001b3100(void *arg0) {
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0xCD0;
    M2C_FIELD(arg0, s16 *, 0x132C) = 0x2D;
    reset_character_animation_playback(temp_s0);
    M2C_FIELD(temp_s0, s32 *, 0x654) = 0x3F800000;
    M2C_FIELD(temp_s0, s32 *, 0x658) = 0;
    M2C_FIELD(temp_s0, s32 *, 0x668) = 0;
}
