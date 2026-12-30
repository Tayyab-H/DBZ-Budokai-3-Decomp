#include "m2c_prelude.h"

void FUN_001a73f0(void);
f32 sinf_0011f4c0(f32);
extern u8 *D_00470570;

typedef union {
    u128 q;
    f32 f[4];
} Vec;

void FUN_001a6ad0(void)
{
    u8 *base = D_00470570;
    u8 *state = base + 0xA0;
    u8 *camera = state + 0xF0;

    if (*(s32 *)(base + 0x88EC) == 0) {
        f32 t;
        s32 weight_bits;
        Vec result;
        u8 *out;
        u8 *goal;
        u8 *position;
        u8 *to;
        u8 *from;

        FUN_001a73f0();
        t = *(f32 *)(state + 0x140) / 50.0f;
        t = t < 0.6f ? t : 0.6f;
        t = sinf_0011f4c0(3.1415927f * (0.4f + t));
        goal = state + *(s32 *)(state + 0x188) * 16;
        out = (u8 *)&result;
        position = camera + 0x10;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(goal)
            mfc1 weight_bits, t
            nop
            qmtc2 weight_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz acc, vf1, vf0x
            vmaddx.xyz vf1, vf2, vf3x
            sqc2 vf1, 0(out)
        }
        from = (u8 *)&result;
        to = camera + 0x10;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(to)
        }
        *(s32 *)(camera + 0x38) |= 1;
        {
            f32 kept = *(f32 *)(camera + 0x34) * (1.0f - t);
            f32 rest_angle = 0.5235988f;
            t = kept + t * rest_angle;
        }
        if (t < 0.08726647f)
            t = 0.08726647f;
        if (!(t <= 3.0543263f))
            t = 3.0543263f;
        *(f32 *)(camera + 0x34) = t;
        *(f32 *)(state + 0x140) += *(f32 *)(base + 0x88F0);
    }
}
