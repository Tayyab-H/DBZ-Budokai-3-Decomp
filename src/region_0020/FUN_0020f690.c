#include "m2c_prelude.h"

extern void *D_0046FDCC;

s32 FUN_0020f690(void) {
    s32 value = M2C_FIELD(D_0046FDCC, s32 *, 0x74);
    M2C_FIELD(D_0046FDCC, s32 *, 0x74) = value + 1;
    if (M2C_FIELD(D_0046FDCC, s32 *, 0x74) >= 0x10) {
        M2C_FIELD(D_0046FDCC, s32 *, 0x74) = 0;
    }
    return value;
}
