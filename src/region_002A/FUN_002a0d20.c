#include "m2c_prelude.h"

extern u8 *D_004708CC;

void FUN_002a0d20(s32 arg0, s32 arg1, s32 arg2) {
    *(s32 *)(*(s32 *)(M2C_FIELD(D_004708CC, s32 *, 0x44) + (arg0 * 4)) + (arg1 * 0xE0)) = arg2;
}
