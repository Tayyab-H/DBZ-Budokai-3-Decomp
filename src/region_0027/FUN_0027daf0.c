#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();

s32 FUN_0027daf0(void *arg0, s32 arg1) {
    memcpy_00125740(arg1, (u8 *)M2C_FIELD(arg0, s32 *, 0x30) + 0x6C, 0xC);
    return 1;
}
