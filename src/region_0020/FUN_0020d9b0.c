#include "m2c_prelude.h"

extern void *D_0046FDCC;

s32 FUN_0020d9b0(void) {
    s32 temp = M2C_FIELD(D_0046FDCC, s32 *, 0x78);
    M2C_FIELD(D_0046FDCC, s32 *, 0x78) = temp + 1;
    if (M2C_FIELD(D_0046FDCC, s32 *, 0x78) >= 8) {
        M2C_FIELD(D_0046FDCC, s32 *, 0x78) = 0;
    }
    return temp;
}
