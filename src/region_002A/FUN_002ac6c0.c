#include "m2c_prelude.h"

extern M2C_UNK D_005BC440[];

s32 FUN_002ac6c0(s32 **arg0, u8 *arg1) {
    u8 *temp_a2;
    u8 *temp_v1;

    temp_a2 = M2C_FIELD(arg1, u8 **, 0x2C);
    temp_v1 = &(*D_005BC440) + (**arg0 * 0x24);
    M2C_FIELD(temp_v1, f32 *, 0x20) = (f32) M2C_FIELD(temp_a2, f32 *, 0xC);
    M2C_FIELD(temp_v1, f32 *, 0x24) = (f32) M2C_FIELD(temp_a2, f32 *, 8);
    M2C_FIELD(temp_v1, f32 *, 0x28) = (f32) M2C_FIELD(temp_a2, f32 *, 4);
    M2C_FIELD(temp_v1, f32 *, 0x2C) = (f32) M2C_FIELD(temp_a2, f32 *, 0);
    return 1;
}
