#include "m2c_prelude.h"
#include "vector_math.h"



void FUN_0020d120(void *out, const void *actor_record, s32 joint, f32 scale)
{
    
    
    union { u128 aligned; f32 lane[4]; } delta;
    {
        f32 *destination = delta.lane;
        const u8 *origin = (const u8 *)((u32)actor_record + 0x650u);
        const u8 *target = *(const u8 *const *)((const u8 *)actor_record + 0x1354) + 0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(target)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(destination)
        }
    }
    scale_normalize_xyz_copy_and_return_length(scale, delta.lane, delta.lane);
    switch (joint) {
    case 24: {
        const u8 *second = (const u8 *)((u32)actor_record + 0x6e0u);
        f32 fraction = 0.5f;
        const u8 *first = (const u8 *)((u32)actor_record + 0x6d0u);
        u32 fraction_bits;
        /* VU0 macro code */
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
        const u8 *second = (const u8 *)((u32)actor_record + 0x740u);
        f32 fraction = 0.5f;
        const u8 *first = (const u8 *)((u32)actor_record + 0x730u);
        u32 fraction_bits;
        /* VU0 macro code */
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
        const u8 *second = (const u8 *)((u32)actor_record + 0x720u);
        f32 fraction = 0.5f;
        const u8 *first = (const u8 *)((u32)actor_record + 0x710u);
        u32 fraction_bits;
        /* VU0 macro code */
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
        const u8 *source = (const u8 *)((u32)actor_record + ((u32)joint << 4) + 0x650u);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(out)
        }
        break;
    }
    }
    {
        const f32 *shift = delta.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(out)
            lqc2 vf2, 0(shift)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
}
