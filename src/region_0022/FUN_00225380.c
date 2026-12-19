#include "m2c_prelude.h"

extern void *D_0046FDFC;

s16 FUN_00225380(void) {
    if (M2C_FIELD(D_0046FDFC, s32 *, 0xE30) & 1) {
        return -1;
    }
    return M2C_FIELD(D_0046FDFC, s16 *, 0xE44);
}
