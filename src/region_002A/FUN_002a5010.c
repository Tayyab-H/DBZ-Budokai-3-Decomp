#include "m2c_prelude.h"

extern s32 D_004700B0;

s32 FUN_002a5010(void *arg0, void *arg1) {
    D_004700B0 = *M2C_FIELD(arg1, s32 **, 0x2C);
    return 1;
}
