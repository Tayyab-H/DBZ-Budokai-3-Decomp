#include "m2c_prelude.h"

extern void FUN_00305130(const f32 *center, f32 *tint, u8 *resource, s32 index, s32 translation);
extern void *D_0047097C;

void FUN_00305590(void)
{
    f32 position[4];
    f32 color[4];
    void *ptr = D_0047097C;
    position[0] = 320.0f;
    position[2] = 0.0f;
    position[1] = 400.0f;
    position[3] = 1.0f;
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    if ((1100.0f < *(f32 *)((u8 *)ptr + 8)) && (*(f32 *)((u8 *)ptr + 8) < 1300.0f)) {
        FUN_00305130(position, color, *(u8 **)((u8 *)ptr + 0x15C), 0, 0x800000);
    } else if ((1400.0f <= *(f32 *)((u8 *)ptr + 8)) && (*(f32 *)((u8 *)ptr + 8) < 1700.0f)) {
        FUN_00305130(position, color, *(u8 **)((u8 *)ptr + 0x15C), 1, 0x800000);
    }
}
