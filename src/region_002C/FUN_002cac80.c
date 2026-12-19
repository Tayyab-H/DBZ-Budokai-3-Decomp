#include "m2c_prelude.h"

extern void *D_0047091C;

s32 FUN_002cac80(void) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(D_0047091C, void **, 0);
    if (M2C_FIELD(temp_a1, s16 *, 0xCAE) == 0x32) {
        M2C_FIELD(D_0047091C, s8 *, 0x30) = (s8) M2C_FIELD(temp_a1, s32 *, 0xBA4);
        return 1;
    }
    return 0;
}
