#include "m2c_prelude.h"

M2C_UNK FUN_002a41d0();
M2C_UNK FUN_002afca0();

void FUN_002a42c0(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0) = (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0x2C), s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    FUN_002afca0((u8 *) arg0 + 0x1C);
    M2C_FIELD(arg0, M2C_UNK (**)(void *, void *), 0x10) = FUN_002a41d0;
    FUN_002a41d0(arg0, arg1);
}
