#include "view_transform_state.h"
#include "motion_object.h"

void build_view_transform_vu_state(ViewTransformRecord *view)
{
    MotionQuaternion inverse;
    MotionQuaternion *out;
    const float *orientation;
    const float *source;

    if ((view->flags & 1u) != 0) {
        refresh_view_transform_orientation(view);
    }

    out = &inverse;
    orientation = view->orientation;
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(orientation)
        vsub.xyz vf1, vf0, vf1
        sqc2 vf1, 0(out)
    }
    write_motion_matrix_from_quaternion(0, &inverse, 0);
    rotate_loaded_vu_matrix_about_z(-view->orientation_angle);

    source = view->source_vector;
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(source)
        vsub.xyzw vf1, vf0, vf1
        vmulax.xyzw acc, vf28, vf1x
        vmadday.xyzw acc, vf29, vf1y
        vmaddaz.xyzw acc, vf30, vf1z
        vmaddw.xyzw vf31, vf31, vf0w
    }
}
