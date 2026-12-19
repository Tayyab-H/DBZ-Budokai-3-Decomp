#include "m2c_prelude.h"

extern u8 D_005BC9E0[];

s32 FUN_002ab450(s32 **arg0, u8 *arg1) {
    u8 *temp_a0;
    u8 *temp_t1;

    temp_t1 = M2C_FIELD(arg1, u8 **, 0x2C);
    temp_a0 = (&(*D_005BC9E0) + ((**arg0 * 0xD) << 5)) + ((M2C_FIELD(temp_t1, s32 *, 0x18) * 0xD) << 4);
    M2C_FIELD(temp_a0, s32 *, 8) = (s32) M2C_FIELD(temp_t1, s32 *, 0x14);
    M2C_FIELD(temp_a0, s32 *, 0xC) = (s32) M2C_FIELD(temp_t1, s32 *, 0x10);
    M2C_FIELD(temp_a0, f32 *, 0x30) = (f32) M2C_FIELD(temp_t1, s32 *, 0xC);
    M2C_FIELD(temp_a0, f32 *, 0x34) = (f32) M2C_FIELD(temp_t1, s32 *, 8);
    M2C_FIELD(temp_a0, f32 *, 0x40) = (f32) ((f32) M2C_FIELD(temp_t1, s32 *, 4) - 0.5f);
    M2C_FIELD(temp_a0, f32 *, 0x44) = (f32) M2C_FIELD(temp_t1, s32 *, 0);
    return 1;
}
