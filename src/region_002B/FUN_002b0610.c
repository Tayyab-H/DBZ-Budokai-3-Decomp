#include "m2c_prelude.h"

extern void FUN_002b05f0();

s32 FUN_002b0610(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x14) = &FUN_002b05f0;
    return 1;
}
