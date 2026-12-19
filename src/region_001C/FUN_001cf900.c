#include "m2c_prelude.h"

extern void *D_00470570;

s32 FUN_001cf900(void *arg0, void *arg1) {
    M2C_FIELD(D_00470570, s8 *, 0x8AAE) = (s8) *M2C_FIELD(arg1, s32 **, 0x2C);
    return 1;
}
