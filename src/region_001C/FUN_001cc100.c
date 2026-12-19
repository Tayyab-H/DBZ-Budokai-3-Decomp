#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cc100(void *arg0, void *arg1) {
    M2C_FIELD(arg1, f32 *, 0x40) = (f32) M2C_FIELD(((*M2C_FIELD(arg1, s32 **, 0x2C) << 5) + D_00470570), f32 *, 0x5C4);
    return 1;
}
