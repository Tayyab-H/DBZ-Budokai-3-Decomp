#include "m2c_prelude.h"

extern void *D_004708CC;

void FUN_002a09a0(s32 arg0, s32 arg1) {
    M2C_FIELD((M2C_FIELD(D_004708CC, s32 *, 0x58) + (arg0 * 0x30)), s32 *, 0x14) = arg1;
}
