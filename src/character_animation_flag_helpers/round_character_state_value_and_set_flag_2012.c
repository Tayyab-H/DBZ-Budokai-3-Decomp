#include "m2c_prelude.h"

void round_character_state_value_and_set_flag_2012(void *arg0) {
    f32 *val = (f32 *)((u8 *)arg0 + 0xC58);
    *val = (f32) (s32) *val;
    M2C_FIELD(arg0, s32 *, 0xC9C) = 0;
    M2C_FIELD(arg0, s8 *, 0x2012) = 1;
}
