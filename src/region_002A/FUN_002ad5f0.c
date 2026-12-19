#include "m2c_prelude.h"

extern f32 D_004708F8;

s32 FUN_002ad5f0(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (*M2C_FIELD(arg1, f32 **, 0x2C) * D_004708F8);
    return 1;
}
