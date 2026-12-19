#include "m2c_prelude.h"

extern s32 D_004700A0;

s32 FUN_002a2fd0(void *arg0, void *arg1) {
    D_004700A0 = *M2C_FIELD(arg1, s32 **, 0x2C);
    return 1;
}
