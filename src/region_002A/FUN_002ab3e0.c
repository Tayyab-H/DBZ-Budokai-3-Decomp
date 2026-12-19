#include "m2c_prelude.h"

extern M2C_UNK D_005BC9E0[];

s32 FUN_002ab3e0(s32 **arg0, u8 *arg1) {
    u8 *temp_t0;
    u8 *temp_v1;

    temp_t0 = M2C_FIELD(arg1, u8 **, 0x2C);
    temp_v1 = (u8 *)D_005BC9E0 + ((**arg0 * 13) << 5) + ((M2C_FIELD(temp_t0, s32 *, 0x10) * 13) << 4);
    M2C_FIELD(temp_v1, f32 *, 0x90) = (f32) M2C_FIELD(temp_t0, f32 *, 0xC);
    M2C_FIELD(temp_v1, f32 *, 0x94) = (f32) M2C_FIELD(temp_t0, f32 *, 8);
    M2C_FIELD(temp_v1, f32 *, 0x98) = (f32) M2C_FIELD(temp_t0, f32 *, 4);
    M2C_FIELD(temp_v1, f32 *, 0x9C) = (f32) M2C_FIELD(temp_t0, f32 *, 0);
    return 1;
}
