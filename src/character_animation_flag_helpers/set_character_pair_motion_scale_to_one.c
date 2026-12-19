#include "m2c_prelude.h"

void set_character_pair_motion_scale_to_one(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xC9C) = 0x3F800000;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x1354), s32 *, 0xC9C) = 0x3F800000;
}
