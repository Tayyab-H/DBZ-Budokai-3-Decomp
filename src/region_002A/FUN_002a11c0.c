#include "m2c_prelude.h"

extern void *D_004708CC;

void FUN_002a11c0(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v1;

    temp_v1 = (u8 *)M2C_FIELD(D_004708CC, s32 *, 0x50) + (arg0 * 8);
    M2C_FIELD(temp_v1, s32 *, 0) = arg1;
    M2C_FIELD(temp_v1, s32 *, 4) = arg2;
}
