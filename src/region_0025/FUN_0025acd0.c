#include "m2c_prelude.h"

void FUN_0021c560(s32 arg0, f32 arg1, f32 arg2, f32 arg3);

s32 FUN_0025acd0(void *arg0, void *arg1)
{
    s32 *p = *(s32 **)((s8 *)arg1 + 0x2C);
    FUN_0021c560(p[3], (f32)p[2], (f32)p[1], (f32)p[0]);
    return 1;
}
