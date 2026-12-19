#include "m2c_prelude.h"

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
extern f32 D_004E0614[];

void FUN_002d3290(s32 buttons, s32 *selection, s32 count, s32 policy)
{
    s32 upper[2] = {0, (s32)((u32)count - 1u)};
    s32 lower[2] = {count - 1, 0};
    s32 old;
    old = *selection;
    if (buttons & 0x80) {
        *selection = (s32)((u32)old - 1u);
        if (*selection < 0) {
            *selection = upper[policy];
        }
    } else if (buttons & 0x20) {
        *selection = (s32)((u32)old + 1u);
        if (*selection >= count) {
            *selection = lower[policy];
        }
    }
    if (old != *selection) {
        FUN_00143f20(0, 0, *D_004E0614);
        if (!(*D_004E0614 <= 0.0f)) {
            FUN_00143d60(0, 0, 2, 0);
        }
    }
}
