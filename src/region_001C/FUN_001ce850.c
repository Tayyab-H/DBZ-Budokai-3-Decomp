#include "m2c_prelude.h"

extern f32 D_004B423C[];

s32 FUN_001ce850(void *arg0, u8 *arg1) {
    (*D_004B423C) = *M2C_FIELD(arg1, f32 **, 0x2C);
    return 1;
}
