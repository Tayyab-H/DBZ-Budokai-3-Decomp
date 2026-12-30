#include "m2c_prelude.h"

s32 advance_pseudorandom_state(s32);
f32 measure_maximum_context_planar_distance(s32, s32);
extern s8 D_0044FAB0[];
extern u8 D_0058BBB0[];
extern u8 *D_00470570;

typedef union {
    u128 q;
    f32 f[4];
} Vec;

s32 FUN_00235d90(u8 *arg0)
{
    s32 context;
    u8 *other;
    u8 *entry;
    u8 *table;
    s16 *thresholds;
    f32 measured;
    s32 distance;
    u8 *state;
    s32 band;
    u8 *weights;
    s32 index;
    u32 weight;
    u32 shift;
    s32 result;
    context = *((s32 *) (arg0 + 0x1350));
    other = *((u8 **) (arg0 + 0x1354));
    entry = D_0058BBB0 + (context * 0xC0);
    table = *((u8 **) (entry + 8));
    thresholds = *((s16 **) (entry + 0xC));
    measured = measure_maximum_context_planar_distance(0, context);
    distance = measured;
    if (distance < thresholds[0]) {
        band = 0;
    } else {
        if (((f32) distance) < (1.2f * ((f32) thresholds[1]))) {
            band = 1;
        } else {
            band = 2;
        }
    }
    weights = table + (band * 9);
    index = D_0044FAB0[*((s16 *) (arg0 + 0xCAC))];
    weight = *((u16 *) ((table + (index * 18)) + 0x2C));
    if (*((s16 *) (other + 0xCAC)) == 15) {
        u8 *guard = *((u8 **) (other + 0x17A0));
        if (guard != 0) {
            s32 flags;
            state = guard + 0x20;
            flags = *((s32 *) state);
            if ((flags & 0x10) && !(flags & 4)) {
                if (measured <= (f32) *((s16 *) (state + 0xA))) {
                    weight = weight >> 2;
                }
            }
        }
    }
    if ((*((s16 *) (other + 0xCAC)) == 9) || (*((s16 *) (other + 0xCAC)) == 5)) {
        weight = weight >> 1;
    }
    shift = (weights[8] * weight) >> 8;
    if (((((u32) advance_pseudorandom_state(0x20)) / 10U) % 100U) < shift) {
        result = 0x23;
        if ((*((s16 *) (D_00470570 + 0x7E2)) == 2) || ((((u32) advance_pseudorandom_state(0x20)) / 10U) & 1)) {
            u8 *from_self = arg0 + 0x650;
            Vec delta;
            u8 *to = (u8 *) &delta;
            u8 *from_other = other + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(from_other)
                lqc2 vf2, 0(from_self)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(to)
            }
            if (!(-((delta.f[2] * ((f32 *) from_self)[2]) - (delta.f[0] * ((f32 *) from_self)[2])) < 0.0f)) {
                result = 0x24;
            } else {
                result = 0x25;
            }
        }
    } else {
        result = -2;
    }
    return result;
}
