#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();

void FUN_002f3f50(void *arg0, s32 arg1) {
    if (arg0 != NULL) {
        memcpy_00125740(arg1, (u8 *)M2C_FIELD(arg0, s32 *, 0x30) + 0x50, 0x10);
    }
}
