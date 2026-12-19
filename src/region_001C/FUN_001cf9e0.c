#include "m2c_prelude.h"

extern M2C_UNK D_001CF990[];

s32 FUN_001cf9e0(u8 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) *M2C_FIELD(arg1, s32 **, 0x2C);
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &(*D_001CF990);
    return 3;
}
