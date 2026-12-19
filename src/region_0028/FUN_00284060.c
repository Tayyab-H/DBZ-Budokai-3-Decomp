#include "m2c_prelude.h"

extern void *D_00470824;

void FUN_00284060(s32 arg0, s32 arg1) {
    M2C_FIELD(D_00470824, s32 *, 0x14) = arg0;
    M2C_FIELD(D_00470824, s32 *, 0xC) = arg0;
    M2C_FIELD(D_00470824, s32 *, 0x10) = arg1;
}
