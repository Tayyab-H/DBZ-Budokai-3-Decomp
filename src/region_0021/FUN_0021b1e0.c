#include "m2c_prelude.h"

extern u8 *D_0046FDFC;
extern f32 D_00470710;

void FUN_0021b1e0(void)
{
    u8 *p;
    f32 time;
    f32 start;
    f32 elapsed;
    f32 duration;
    f32 ramp;
    f32 value;
    s32 state;
    s32 mode;

    p = D_0046FDFC;
    time = *((f32 *)(p + 0xE00)) + D_00470710;
    *((f32 *)(p + 0xE00)) = time;
    if (!(time <= *((f32 *)(p + 0xE08)))) {
        *((s32 *)(p + 0xDF8)) = 0;
        return;
    }
    start = *((f32 *)(p + 0xE04));
    if (!(time < start)) {
        elapsed = time - start;
        duration = *((f32 *)(p + 0xE0C));
        ramp = *((f32 *)(p + 0xE10));
        mode = *((s32 *)(p + 0xDFC));
        switch (mode) {
        case 0:
            if (!(elapsed < ramp)) {
                elapsed -= ramp;
                *((s32 *)(p + 0xDF8)) = 1;
                duration -= ramp;
            }
            break;
        case 1:
            duration -= ramp;
            if (!(elapsed < duration)) {
                *((s32 *)(p + 0xDF8)) = 3;
            }
            break;
        case 2:
            duration /= 2.0f;
            ramp /= 2.0f;
            if (!(elapsed < duration)) {
                elapsed -= duration;
                if (!(elapsed < ramp)) {
                    elapsed -= ramp;
                    *((s32 *)(p + 0xDF8)) = 1;
                    duration -= ramp;
                }
            } else {
                duration -= ramp;
                if (!(elapsed < duration)) {
                    *((s32 *)(p + 0xDF8)) = 3;
                }
            }
            break;
        case 3:
            duration /= 2.0f;
            ramp /= 2.0f;
            if (!(elapsed < duration)) {
                elapsed -= duration;
                if (!(elapsed < duration)) {
                    *((s32 *)(p + 0xDF8)) = 3;
                }
            } else {
                duration -= ramp;
                if (!(elapsed < ramp)) {
                    elapsed -= ramp;
                    *((s32 *)(p + 0xDF8)) = 1;
                    duration -= ramp;
                }
            }
            break;
        }
        state = *((s32 *)(p + 0xDF8));
        switch (state) {
        case 1:
            value = 1.0f - (elapsed / duration);
            break;
        case 2:
            value = elapsed / duration;
            break;
        case 3:
            value = 1.0f;
            break;
        default:
            value = 0.0f;
            break;
        }
        if (value < 0.0f) {
            value = 0.0f;
        }
        if (!(value <= 1.0f)) {
            value = 1.0f;
        }
        *((f32 *)(p + 0xE2C)) = value;
    }
}
