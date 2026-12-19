#include "m2c_prelude.h"

void FUN_0028ebf0(u8 *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, u16 *, 0x30) = (u16) ((M2C_FIELD(arg0, u16 *, 0x30) & ~1) | arg1);
    M2C_FIELD(arg0, s32 *, 0x44) = arg2;
}
