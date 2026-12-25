#include "m2c_prelude.h"
extern f32 D_0047CAD0[];
extern f32 D_0047CADC[];
static inline void setw(f32 w) { *D_0047CADC = w; }
s32 FUN_002ac930(void *arg0, u8 *arg1)
{
    union { u128 align; f32 v[4]; u32 words[4]; } local;
    f32 *src = *(f32 **)(arg1 + 0x2C);
    f32 z, y, x;
    f32 *dst = D_0047CAD0;
    f32 *source = local.v;
    x = src[0];
    y = src[1];
    z = src[2];
    local.v[0] = z;
    local.words[3] = 0x3F800000;
    local.v[1] = y;
    local.v[2] = x;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(dst)
    }
    setw(0.0f);
    return 1;
}