#include "m2c_prelude.h"

extern void FUN_002a3cd0();

s32 FUN_002a3de0(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0x42080000;
    M2C_FIELD(arg0, s32 *, 0x38) = 0x3FE1E1E2;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &FUN_002a3cd0;
    return 3;
}
