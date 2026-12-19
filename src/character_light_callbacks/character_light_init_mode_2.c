#include "m2c_prelude.h"

void character_light_init_mode_2(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s32 *, 4) = 2;
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg1, s32 *, 0x10);
}
