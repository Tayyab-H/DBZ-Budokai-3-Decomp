#include "m2c_prelude.h"

void motion_float_angles_to_quaternion(float *, float, float, float);
void FUN_00209950(u8 *, float *, s32);
extern s32 D_0047079C;
extern u8 *D_0058EE50[];

s32 FUN_00260690(u8 *arg0, u8 *arg1)
{
    float sp20[4];
    u8 *temp_s0;
    u8 *temp_a0;
    float x, y, z;
    temp_a0 = *(u8 **)(arg1 + 0x2C);
    z = *(float *)(temp_a0 + 8);
    y = *(float *)(temp_a0 + 4);
    x = *(float *)(temp_a0 + 0);
    temp_s0 = D_0058EE50[*(s32 *)(temp_a0 + 0xC)];
    if (D_0047079C != 0) return 1;
    if (temp_s0 != 0) {
        motion_float_angles_to_quaternion(sp20, (3.1415927f * (2.0f * z)) / 360.0f, (3.1415927f * (2.0f * y)) / 360.0f, (3.1415927f * (2.0f * x)) / 360.0f);
        FUN_00209950(temp_s0, sp20, 0);
    }
    return 1;
}
