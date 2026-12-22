#include "m2c_prelude.h"
#include <stdint.h>

typedef union MotionSelectionVector {
    u128 alignment;
    f32 component[4];
} MotionSelectionVector;

typedef struct MotionSelectionRecord {
    MotionSelectionVector position;
    MotionSelectionVector offset;
    u8 opaque_20[0x34];
    s16 mode;
    u8 opaque_56[0x16];
    u8 *object;
    u32 opaque_70;
    u32 flags;
    s32 index;
} MotionSelectionRecord;

void FUN_0020d120(MotionSelectionRecord *, const u8 *, s32, f32);
void FUN_0020d290(MotionSelectionRecord *, const u8 *, s32, f32);
void FUN_0020cf60(MotionSelectionRecord *, const u8 *, s32, f32, f32);

void FUN_0020c600(MotionSelectionRecord *record)
{
    MotionSelectionVector selection;
    switch (record->mode) {
    case 0:
        {
            const MotionSelectionVector *source = &record->offset;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(record)
            }
        }
        break;
    case 1:
        {
            u32 object = (u32)record->object;
            u32 index = (u32)record->index;
            switch (index) {
            case 24:
                {
                    const u8 *first = (const u8 *)(object + 0x6e0u);
                    f32 ratio = 0.5f;
                    const u8 *second = (const u8 *)(object + 0x6d0u);
                    u32 bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            case 23:
                {
                    const u8 *first = (const u8 *)(object + 0x740u);
                    f32 ratio = 0.5f;
                    const u8 *second = (const u8 *)(object + 0x730u);
                    u32 bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            case 25:
                {
                    const u8 *first = (const u8 *)(object + 0x720u);
                    f32 ratio = 0.5f;
                    const u8 *second = (const u8 *)(object + 0x710u);
                    u32 bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            default:
                {
                    const u8 *source = (const u8 *)(object + (index << 4) + 0x650u);
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(source)
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            }
            break;
        }
    case 2:
        {
            u32 object = (u32)record->object;
            u32 index = (u32)record->index;
            switch (index) {
            case 24:
                {
                    MotionSelectionVector *destination;
                    const u8 *first;
                    const u8 *second;
                    f32 ratio;
                    u32 bits;
                    destination = &selection;
                    first = (const u8 *)(object + 0x6e0u);
                    second = (const u8 *)(object + 0x6d0u);
                    ratio = 0.5f;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(destination)
                    }
                }
                break;
            case 23:
                {
                    MotionSelectionVector *destination;
                    const u8 *first;
                    const u8 *second;
                    f32 ratio;
                    u32 bits;
                    destination = &selection;
                    first = (const u8 *)(object + 0x740u);
                    second = (const u8 *)(object + 0x730u);
                    ratio = 0.5f;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(destination)
                    }
                }
                break;
            case 25:
                {
                    MotionSelectionVector *destination;
                    const u8 *first;
                    const u8 *second;
                    f32 ratio;
                    u32 bits;
                    destination = &selection;
                    first = (const u8 *)(object + 0x720u);
                    second = (const u8 *)(object + 0x710u);
                    ratio = 0.5f;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(destination)
                    }
                }
                break;
            default:
                {
                    const u8 *source = (const u8 *)(object + (index << 4) + 0x650u);
                    MotionSelectionVector *out = &selection;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(source)
                        sqc2 vf1, 0(out)
                    }
                }
                break;
            }
            {
                MotionSelectionVector *source = &selection;
                MotionSelectionVector *offset = &record->offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    lqc2 vf2, 0(offset)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(record)
                }
            }
            break;
        }
    case 3:
        FUN_0020d120(record, record->object, record->index, record->offset.component[0]);
        break;
    case 4:
        FUN_0020d290(record, record->object, record->index, record->offset.component[2]);
        break;
    case 5:
        FUN_0020cf60(record, record->object, record->index, record->offset.component[0], record->offset.component[2]);
        break;
    case 6:
        {
            u32 host = (u32)record->object;
            u32 index = (u32)record->index;
            u32 object = *(const u32 *)(host + 0x1354u);
            switch (index) {
            case 24:
                {
                    const u8 *first = (const u8 *)(object + 0x6e0u);
                    f32 ratio = 0.5f;
                    const u8 *second = (const u8 *)(object + 0x6d0u);
                    u32 bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            case 23:
                {
                    const u8 *first = (const u8 *)(object + 0x740u);
                    f32 ratio = 0.5f;
                    const u8 *second = (const u8 *)(object + 0x730u);
                    u32 bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            case 25:
                {
                    const u8 *first = (const u8 *)(object + 0x720u);
                    f32 ratio = 0.5f;
                    const u8 *second = (const u8 *)(object + 0x710u);
                    u32 bits;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            default:
                {
                    const u8 *source = (const u8 *)(object + (index << 4) + 0x650u);
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(source)
                        sqc2 vf1, 0(record)
                    }
                }
                return;
            }
            break;
        }
    case 7:
        {
            u32 host = (u32)record->object;
            u32 index = (u32)record->index;
            u32 object = *(const u32 *)(host + 0x1354u);
            switch (index) {
            case 24:
                {
                    MotionSelectionVector *destination;
                    const u8 *first;
                    const u8 *second;
                    f32 ratio;
                    u32 bits;
                    first = (const u8 *)(object + 0x6e0u);
                    second = (const u8 *)(object + 0x6d0u);
                    destination = &selection;
                    ratio = 0.5f;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(destination)
                    }
                }
                break;
            case 23:
                {
                    MotionSelectionVector *destination;
                    const u8 *first;
                    const u8 *second;
                    f32 ratio;
                    u32 bits;
                    first = (const u8 *)(object + 0x740u);
                    second = (const u8 *)(object + 0x730u);
                    destination = &selection;
                    ratio = 0.5f;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(destination)
                    }
                }
                break;
            case 25:
                {
                    MotionSelectionVector *destination;
                    const u8 *first;
                    const u8 *second;
                    f32 ratio;
                    u32 bits;
                    first = (const u8 *)(object + 0x720u);
                    second = (const u8 *)(object + 0x710u);
                    destination = &selection;
                    ratio = 0.5f;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(first)
                        lqc2 vf2, 0(second)
                        mfc1 bits, ratio
                        qmtc2 bits, vf3
                        vsub.xyz vf2, vf2, vf1
                        vaddax.xyz ACC, vf1, vf0x
                        vmaddx.xyz vf1, vf2, vf3x
                        sqc2 vf1, 0(destination)
                    }
                }
                break;
            default:
                {
                    const u8 *source = (const u8 *)(object + (index << 4) + 0x650u);
                    MotionSelectionVector *out = &selection;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1, 0(source)
                        sqc2 vf1, 0(out)
                    }
                }
                break;
            }
            {
                MotionSelectionVector *source = &selection;
                MotionSelectionVector *offset = &record->offset;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(source)
                    lqc2 vf2, 0(offset)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(record)
                }
            }
            break;
        }
    case 8:
        FUN_0020d120(record, *(const u8 **)(record->object + 0x1354), record->index, record->offset.component[0]);
        break;
    case 9:
        FUN_0020d290(record, *(const u8 **)(record->object + 0x1354), record->index, record->offset.component[2]);
        break;
    case 10:
        FUN_0020cf60(record, *(const u8 **)(record->object + 0x1354), record->index, record->offset.component[0], record->offset.component[2]);
        break;
    case 11:
        {
            const MotionSelectionVector *source = &record->offset;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(record)
            }
        }
        record->flags |= 1u;
        break;
    case 12:
        {
            const MotionSelectionVector *source = &record->offset;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(record)
            }
        }
        record->flags |= 0x40u;
        record->flags |= 1u;
        break;
    }
}
