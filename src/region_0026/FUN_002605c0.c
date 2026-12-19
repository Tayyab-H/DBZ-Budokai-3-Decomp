#include "m2c_prelude.h"

void motion_float_angles_to_quaternion(f32 *, f32, f32, f32);
void FUN_00209850(u8 *, f32 *);
extern s32 D_0047079C;
extern u8 *D_0058EE50[];

s32 FUN_002605c0(u8 *arg0, u8 *arg1)
{
    f32 sp20[4];
    u8 *temp_s0;
    u8 *temp_a0;
    f32 x, y, z;
    temp_a0 = *(u8 **)(arg1 + 0x2C);
    z = *(f32 *)(temp_a0 + 8);
    y = *(f32 *)(temp_a0 + 4);
    x = *(f32 *)(temp_a0 + 0);
    temp_s0 = D_0058EE50[*(s32 *)(temp_a0 + 0xC)];
    if (D_0047079C != 0) {
        return 1;
    }
    if (temp_s0 != 0) {
        motion_float_angles_to_quaternion(sp20, (3.1415927f * (2.0f * z)) / 360.0f, (3.1415927f * (2.0f * y)) / 360.0f, (3.1415927f * (2.0f * x)) / 360.0f);
        FUN_00209850(temp_s0, sp20);
    }
    return 1;
}
