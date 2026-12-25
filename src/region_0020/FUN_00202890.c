
#include "m2c_prelude.h"

typedef struct Event Event;
typedef union {
    s128 alignment;
    f32 lane[4];
} DescriptorVector;
extern f32 D_0051D9AC[];
u32 advance_pseudorandom_state(s32 steps);

void FUN_00202890(s32 context, Event *event, void *data)
{
    DescriptorVector offset;
    u8 *target = (u8 *)data;
    const u8 *e = (const u8 *)event;
    f32 magnitude = *(const f32 *)(e + 0x30) * D_0051D9AC[0];

    {
        f32 *delta = offset.lane;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(delta)
        }
    }
    if (*(const u32 *)(e + 8) & 4u) {
        offset.lane[0] = magnitude * ((f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f);
    }
    if (*(const u32 *)(e + 8) & 8u) {
        offset.lane[1] = magnitude * ((f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f);
    }
    if (*(const u32 *)(e + 8) & 16u) {
        offset.lane[2] = magnitude * ((f32)(advance_pseudorandom_state(8) & 0xFFu) / 255.0f - 0.5f);
    }
    {
        u8 *position = target + 0x10;
        const f32 *delta = offset.lane;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(delta)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
}
