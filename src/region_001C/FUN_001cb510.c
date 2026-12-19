#include "m2c_prelude.h"

extern void FUN_001cb4a0();

s32 FUN_001cb510(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &FUN_001cb4a0;
    return 3;
}
