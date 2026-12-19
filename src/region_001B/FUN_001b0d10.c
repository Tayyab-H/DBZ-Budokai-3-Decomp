#include "m2c_prelude.h"

extern u8 *D_00470570;

s32 FUN_001b0d10(void) {
    if (D_00470570 == NULL) {
        return -2;
    }
    if (M2C_FIELD(D_00470570, s8 *, 0x8AAC) != 0) {
        return M2C_FIELD(D_00470570, s32 *, 0x88F8);
    }
    return -1;
}
