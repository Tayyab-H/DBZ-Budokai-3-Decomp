#include "m2c_prelude.h"

extern u8 *D_004708CC;

void FUN_002a07d0(s32 arg0, s32 arg1, f32 fparg0) {
    u8 *temp_a0;

    temp_a0 = (unsigned char *) (*(s32 *)(M2C_FIELD(D_004708CC, s32 *, 0x4C) + (arg0 * 4)) + (arg1 * 0x2C));
    if (M2C_FIELD(temp_a0, s32 *, 4) >= 0) {
        M2C_FIELD(temp_a0, f32 *, 0x20) = fparg0;
    }
    if (M2C_FIELD(temp_a0, s32 *, 0) >= 0) {
        M2C_FIELD(temp_a0, f32 *, 0x20) = fparg0;
    }
}
