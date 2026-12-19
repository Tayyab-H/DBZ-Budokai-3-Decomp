#include "m2c_prelude.h"

M2C_UNK FUN_002a3910();
M2C_UNK FUN_002afca0();

void FUN_002a39c0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    FUN_002afca0((u8 *)arg0 + 0x1C);
    M2C_FIELD(arg0, M2C_UNK (**)(void *, s32), 0x10) = FUN_002a3910;
    FUN_002a3910(arg0, arg1);
}
