#include "m2c_prelude.h"

M2C_UNK FUN_0020a4d0();
s32 FUN_0020a5f0();

s32 FUN_00260210(u8 *arg0) {
    if ((M2C_FIELD(M2C_FIELD(arg0, u8 **, 0), s32 *, 0xC) != 3) && (FUN_0020a5f0(M2C_FIELD(arg0, s8 *, 0x28)) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
        return 1;
    }
    FUN_0020a4d0(M2C_FIELD(arg0, s8 *, 0x28));
    return 3;
}
