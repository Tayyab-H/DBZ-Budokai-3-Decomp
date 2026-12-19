#include "m2c_prelude.h"

extern M2C_UNK D_002AA480[];
extern M2C_UNK D_004708F0;

s32 FUN_002aa4e0(u8 *arg0, u8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) *M2C_FIELD(arg1, s32 **, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x2C) = *(f32 *)((u8 *)&D_004708F0 + *M2C_FIELD(arg0, s32 **, 0) * 4);
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &(*D_002AA480);
    return 3;
}
