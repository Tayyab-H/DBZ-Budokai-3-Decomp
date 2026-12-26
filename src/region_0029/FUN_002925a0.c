#include "m2c_prelude.h"
#include "transform_bounds.h"
#include "vector_math.h"

typedef struct {
    s32 kind;
    u8 pad04[8];
    f32 radius;
    f32 position[4];
    u8 pad20[0x20];
} HyperControlRecord;
typedef union {
    s128 alignment;
    f32 component[4];
} HyperControlVector;

extern const u8 D_005AA6F0[];
extern const u8 *D_004708A4;
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern s32 evaluate_hyper_control_condition_record(u8 *record);

HyperControlRecord *FUN_002925a0(u8 *context)
{
    s32 i;
    HyperControlRecord *record;
    HyperControlRecord *best;
    const f32 *origin;
    f32 best_distance;
    f32 width, half_width, wraps;
    HyperControlVector vector;

    push_vu_register_state(D_005AA6F0);
    best_distance = 5000000.0f;
    best = 0;
    record = (HyperControlRecord *) (context + 0x80);
    origin = (const f32 *)(context + 0x11C0);
    wraps = (f32)*(const s8 *)(D_004708A4 + 0x1AE0);
    width = 4000.0f * wraps;
    half_width = 2000.0f * wraps;
    for (i = 0; i < 64; ++i, ++record) {
        f32 distance;
        f32 x, z;
        if (record->kind == -1)
            continue;
        {
            f32 *dst = vector.component;
            const f32 *position = record->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                lqc2 vf2, 0(origin)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
        }
        x = vector.component[0];
        if (x < -half_width)
            vector.component[0] = x + width;
        else if (!(x <= half_width))
            vector.component[0] = x - width;
        z = vector.component[2];
        if (z < -half_width)
            vector.component[2] = z + width;
        else if (!(z <= half_width))
            vector.component[2] = z - width;
        if (!((distance = length_xyz(vector.component)) <= record->radius))
            continue;
        if (best_distance <= distance)
            continue;
        {
            f32 *dst = vector.component;
            const f32 *position = record->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(position)
                vmulax.xyzw ACC, vf28, vf1x
                vmadday.xyzw ACC, vf29, vf1y
                vmaddaz.xyzw ACC, vf30, vf1z
                vmaddw.xyzw vf1, vf31, vf0w
                sqc2 vf1, 0(dst)
            }
        }
        vector.component[1] = -vector.component[1];
        vector.component[2] = -vector.component[2];
        if (!is_transform_position_rejected_by_bounds(0, vector.component, 0.0f)
            && evaluate_hyper_control_condition_record((u8 *)record)) {
            best_distance = distance;
            best = record;
        }
    }
    pop_vu_register_states(1);
    return best;
}
