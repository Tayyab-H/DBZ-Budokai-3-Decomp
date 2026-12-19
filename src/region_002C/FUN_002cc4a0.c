#include "m2c_prelude.h"

extern void *D_0047091C;

s32 FUN_002cc4a0(void) {
    if (D_0047091C != NULL) {
        return M2C_FIELD(D_0047091C, s32 *, 8);
    }
    return -1;
}
