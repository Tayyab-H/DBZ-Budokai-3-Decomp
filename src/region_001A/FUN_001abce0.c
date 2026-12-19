#include "m2c_prelude.h"

void memset_001258f8(void *dst, s32 c, u32 n);

void FUN_001abce0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x42C) = 0;
    M2C_FIELD(arg0, s16 *, 0x42E) = 0;
    M2C_FIELD(arg0, s16 *, 0x430) = 0;
    M2C_FIELD(arg0, s16 *, 0x432) = 0;
    memset_001258f8((u8 *)arg0 + 0x434, 0, 8);
    M2C_FIELD(arg0, s8 *, 0x43C) = 0;
    M2C_FIELD(arg0, s8 *, 0x43D) = 0;
}
