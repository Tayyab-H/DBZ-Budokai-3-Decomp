#include "m2c_prelude.h"

s32 is_character_pair_motion_action_ready(u8 *arg0) {
    f32 temp_f1;
    s32 var_v0;

    if (M2C_FIELD(arg0, s8 *, 0x2003) <= 0) {
        return 0;
    }
    if (M2C_FIELD(arg0, s8 *, 0x2004) == 0) {
        return 0;
    }
    temp_f1 = 360.0f * ((f32) M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x1354), s32 *, 0x17AC) / 65536.0f);
    if (!(temp_f1 <= 90.0f) && (temp_f1 < 270.0f)) {
        var_v0 = 1;
    } else {
        var_v0 = 0;
    }
    if ((var_v0 == 0) && (M2C_FIELD(arg0, s8 *, 0xAC9) > 0)) {
        return 0;
    }
    return 1;
}
