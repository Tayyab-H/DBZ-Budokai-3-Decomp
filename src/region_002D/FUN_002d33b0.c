#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
M2C_UNK FUN_00143f20(s32, s32, f32);
extern f32 D_004E0614[];

void FUN_002d33b0(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 upper[2] = {arg2, arg3 - 1};
    s32 lower[2] = {arg3 - 1, arg2};
    s32 old;
    old = *arg1;
    if (arg0 & 0x10) {
        *arg1 = old - 1;
        if (*arg1 < arg2) {
            *arg1 = upper[arg4];
        }
    } else if (arg0 & 0x40) {
        *arg1 = old + 1;
        if (*arg1 >= arg3) {
            *arg1 = lower[arg4];
        }
    }
    if (old != *arg1) {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!(*D_004E0614 <= 0.0f)) {
            FUN_00143d60(0, 0, 2, 0);
        }
    }
}
