#include "m2c_prelude.h"

typedef union {
    u128 alignment;
    f32 value[4];
} DirectionVector;

extern DirectionVector D_00454280;
extern const DirectionVector *D_004708C4;
extern void normalize_vector3_in_place(f32 *);

void update_derived_render_direction(const f32 *source)
{
    if (source != 0) {
        DirectionVector *out = &D_00454280;
        /* VU0: copy the aligned input vector to the original shared destination. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(out)
        }
        normalize_vector3_in_place(D_00454280.value);
    } else if ((source = (const f32 *)D_004708C4) != 0) {
        DirectionVector *out = &D_00454280;
        const f32 *second = source + 4;
        /* VU0: retain the stock xyz subtraction and register's original w lane. */
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(source)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(out)
        }
        normalize_vector3_in_place(D_00454280.value);
    } else {
        D_00454280.value[0] = 0.0f;
        D_00454280.value[1] = 0.0f;
        D_00454280.value[2] = -1.0f;
        D_00454280.value[3] = 1.0f;
    }
}
