#include "m2c_prelude.h"

typedef union JointPosition {
    u128 alignment;
    f32 lane[4];
} JointPosition;

extern u8 *D_00470570;
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);

void FUN_0020cf60(JointPosition *out, const u8 *actor, u32 joint, f32 partner_scale, f32 scene_scale)
{
    JointPosition displacement;
    {
        JointPosition *delta = &displacement;
        const u8 *origin = actor + 0x650;
        const u8 *reference = *(const u8 **)(D_00470570 + 0x264);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(reference)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(delta)
        }
    }
    scale_normalize_xyz_copy_and_return_length(scene_scale, displacement.lane, displacement.lane);

    switch (joint) {
    case 24: {
        const u8 *second = actor + 0x6E0;
        f32 fraction = 0.5f;
        const u8 *first = actor + 0x6D0;
        u32 bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 bits, fraction
            nop
            qmtc2 bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }
    case 23: {
        const u8 *second = actor + 0x740;
        f32 fraction = 0.5f;
        const u8 *first = actor + 0x730;
        u32 bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 bits, fraction
            nop
            qmtc2 bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }
    case 25: {
        const u8 *second = actor + 0x720;
        f32 fraction = 0.5f;
        const u8 *first = actor + 0x710;
        u32 bits;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 bits, fraction
            nop
            qmtc2 bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }
    default: {
        const u8 *position = (const u8 *)((u32)actor + (joint << 4) + 0x650);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            sqc2 vf1, 0(out)
        }
        break;
    }
    }

    {
        const JointPosition *shift = &displacement;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(out)
            lqc2 vf2, 0(shift)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
    {
        JointPosition *delta = &displacement; const u8 *origin = actor + 0x650;
        
        const u8 *partner = *(const u8 **)(actor + 0x1354) + 0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(partner)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(delta)
        }
    }
    scale_normalize_xyz_copy_and_return_length(partner_scale, displacement.lane, displacement.lane);
    {
        const JointPosition *shift = &displacement;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(out)
            lqc2 vf2, 0(shift)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
    }
}
