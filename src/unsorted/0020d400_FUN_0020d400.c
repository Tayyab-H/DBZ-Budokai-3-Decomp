#include "m2c_prelude.h"

void FUN_0020d400(void *out, const void *actor_record, u32 joint)
{
    u32 actor = (u32)actor_record;
    switch (joint) {
    case 24: {
        const u8 *second = (const u8 *)(actor + 0x6e0u);
        f32 fraction = 0.5f;
        const u8 *first = (const u8 *)(actor + 0x6d0u);
        u32 fraction_bits;
        /* Original VU0 midpoint operation retains the second vector's W. */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 fraction_bits, fraction
            nop
            qmtc2 fraction_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }
    case 23: {
        const u8 *second = (const u8 *)(actor + 0x740u);
        f32 fraction = 0.5f;
        const u8 *first = (const u8 *)(actor + 0x730u);
        u32 fraction_bits;
        /* Original VU0 midpoint operation retains the second vector's W. */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 fraction_bits, fraction
            nop
            qmtc2 fraction_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }
    case 25: {
        const u8 *second = (const u8 *)(actor + 0x720u);
        f32 fraction = 0.5f;
        const u8 *first = (const u8 *)(actor + 0x710u);
        u32 fraction_bits;
        /* Original VU0 midpoint operation retains the second vector's W. */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 fraction_bits, fraction
            nop
            qmtc2 fraction_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }
    default: {
        const u8 *source = (const u8 *)(actor + (joint << 4) + 0x650u);
        /* Original VU0 copy of the selected joint position. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(out)
        }
        break;
    }
    }
}
