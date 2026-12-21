
#include "m2c_prelude.h"
#include "motion_object.h"
#include "view_transform_state.h"
#include "vu_matrix_state.h"

typedef union {
    s128 align;
    f32 lane[4];
} ViewDirection;

int transform_view_direction_and_accumulate(ViewTransformRecord *view, const f32 direction[4])
{
    ViewDirection transformed;
    s32 result;

    if (view->flags & 1u) {
        refresh_view_transform_orientation(view);
    }
    push_vu_register_state(0);
    write_motion_matrix_from_quaternion(0, (const MotionQuaternion *)view->orientation, 0);
    rotate_loaded_vu_matrix_pair_about_z(-view->orientation_angle);
    {
        f32 *delta = transformed.lane;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(direction)
            vmulax.xyzw ACC, vf28, vf1x
            vmadday.xyzw ACC, vf29, vf1y
            vmaddz.xyz vf1, vf30, vf1z
            sqc2 vf1, 0(delta)
        }
    }
    result = pop_vu_register_states(1);
    {
        f32 *first = view->source_vector;
        const f32 *delta = transformed.lane;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(first)
            lqc2 vf2, 0(delta)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(first)
        }
    }
    {
        f32 *second = view->vector_operand_10;
        const f32 *delta = transformed.lane;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(delta)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(second)
        }
    }
    return result;
}
