#include "m2c_prelude.h"

extern void *D_00470820;

void FUN_00283bd0(s32 arg0) {
    M2C_FIELD(D_00470820, s32 *, 0x48) = 2;
    M2C_FIELD(D_00470820, s16 *, 0x60) = (s16)arg0;
}
