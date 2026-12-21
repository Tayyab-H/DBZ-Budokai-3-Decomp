#include "m2c_prelude.h"
#include "vu_matrix_state.h"

typedef union JointPosition {
    u128 alignment;
    f32 lane[4];
} JointPosition;

typedef struct EffectMatrixSlot {
    JointPosition position;
    u8 reserved_010[0x30];
    f32 transform[4][4];
    u8 reserved_080[0x20c0];
} EffectMatrixSlot;

typedef char SlotSize[(sizeof(EffectMatrixSlot) == 0x2140) ? 1 : -1];

extern EffectMatrixSlot D_00568C90[];

void FUN_0020e8f0(s32 slot, const void *actor_record, u32 joint_or_destination)
{
    JointPosition translation;
    EffectMatrixSlot *entry = (EffectMatrixSlot *)((u32)D_00568C90 + (u32)slot * 0x2140u);
    u32 actor = (u32)actor_record;
    switch (joint_or_destination) {
    case 24: {
        const u8 *second = (const u8 *)(actor + 0x6e0u);
        const u8 *first = (const u8 *)(actor + 0x6d0u);
        f32 fraction;
        u32 fraction_bits;
        joint_or_destination = (u32)&translation;
        fraction = 0.5f;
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
            sqc2 vf1, 0(joint_or_destination)
        }
        break;
    }
    case 23: {
        const u8 *second = (const u8 *)(actor + 0x740u);
        const u8 *first = (const u8 *)(actor + 0x730u);
        f32 fraction;
        u32 fraction_bits;
        joint_or_destination = (u32)&translation;
        fraction = 0.5f;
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
            sqc2 vf1, 0(joint_or_destination)
        }
        break;
    }
    case 25: {
        const u8 *second = (const u8 *)(actor + 0x720u);
        const u8 *first = (const u8 *)(actor + 0x710u);
        f32 fraction;
        u32 fraction_bits;
        joint_or_destination = (u32)&translation;
        fraction = 0.5f;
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
            sqc2 vf1, 0(joint_or_destination)
        }
        break;
    }
    default: {
        const u8 *source = (const u8 *)(actor + (joint_or_destination << 4) + 0x650u);
        JointPosition *out = &translation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(out)
        }
        break;
    }
    }
    {
        const JointPosition *position = &translation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            sqc2 vf1, 0(entry)
        }
    }
    save_vu_matrix_and_load_optional(entry->transform);
    {
        const JointPosition *position = &translation;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf31, 0(position)
        }
    }
    {
        u8 *matrix = (u8 *)entry->transform;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf28, 0(matrix)
            sqc2 vf29, 0x10(matrix)
            sqc2 vf30, 0x20(matrix)
            sqc2 vf31, 0x30(matrix)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
}
