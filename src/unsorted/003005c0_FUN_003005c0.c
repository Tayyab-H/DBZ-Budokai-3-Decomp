#include "m2c_prelude.h"
typedef void (*TaskCallback)(u8 *);
extern void FUN_00300610(u8 *);
void FUN_003005c0(void *task)
{
    u8 *object = (u8 *)task;
    u8 *state = object + 0x30;
    u8 *child = *(u8 **)(object + 0x48);
    if (*(s8 *)(child + 0x4) == 1) {
        *(f32 *)(state + 0xC) = *(f32 *)(child + 0x10) - 50.0f;
        (*(u8 **)(state + 0x18))[0x4] = 2;
        *(TaskCallback *)(object + 0x1C) =
            FUN_00300610 == 0 ? (TaskCallback)0 : FUN_00300610;
    }
}
