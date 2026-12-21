#include "m2c_prelude.h"
#include "vector_math.h"

typedef struct Event Event;
typedef union {
    s128 alignment;
    f32 component[4];
} DescriptorVector;

extern f32 D_0051D9AC[];

void FUN_00202a40(s32 context, Event *event, void *data)
{
    DescriptorVector change;
    DescriptorVector direction;
    DescriptorVector origin;
    u8 *target = (u8 *)data;
    const u8 *e = (const u8 *)event;
    f32 frame = D_0051D9AC[0];

    {
        f32 *dst = origin.component;
        const u8 *source = e + 0x30;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(dst)
        }
    }
    if (*(const u32 *)(e + 8) & 1u) {
        f32 *dst;
        const u8 *source;

        source = (const u8 *)(u32)context + 0x10;
        dst = origin.component;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(source)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    {
        f32 *dst;
        const u8 *first;
        const f32 *second;

        first = target + 0x10;
        second = origin.component;
        dst = direction.component;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(first)
            lqc2 vf2, 0(second)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    normalize_vector3_in_place(direction.component);
    scale_vector4(0.5f * (frame * (*(const f32 *)(e + 0x40) * frame)),
                  change.component, direction.component);
    {
        u8 *position = target + 0x10;
        const f32 *delta = change.component;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(delta)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
    scale_vector4(*(const f32 *)(e + 0x40) * frame,
                  change.component, direction.component);
    {
        u8 *velocity = target + 0x20;
        const f32 *delta = change.component;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(velocity)
            lqc2 vf2, 0(delta)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(velocity)
        }
    }
}
