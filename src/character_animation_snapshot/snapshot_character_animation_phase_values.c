#include "m2c_prelude.h"

void snapshot_character_animation_phase_values(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x17B0) = (s32) M2C_FIELD(arg0, s32 *, 0x17A4);
    M2C_FIELD(arg0, s32 *, 0x17B4) = (s32) M2C_FIELD(arg0, s32 *, 0x17A8);
    M2C_FIELD(arg0, s32 *, 0x17B8) = (s32) M2C_FIELD(arg0, s32 *, 0x17AC);
}
