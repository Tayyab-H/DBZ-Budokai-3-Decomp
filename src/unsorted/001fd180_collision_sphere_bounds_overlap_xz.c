#include "m2c_prelude.h"
#include "collision_segment_geometry.h"
#include "vector_math.h"

extern s32 D_0051CD28[];
typedef union { u128 aligned; f32 f[4]; } AlignedCenter;

s32 collision_sphere_bounds_overlap_xz(const CollisionSphereOverlapRecord *first,
                                       const CollisionSphereOverlapRecord *second)
{
    AlignedCenter second_center, first_center;
    AlignedCenter *out;
    f32 distance;
    if (!D_0051CD28[0])
        return 0;
    out = &first_center;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(first)
        sqc2 vf1, 0(out)
    }
    out = &second_center;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(second)
        sqc2 vf1, 0(out)
    }
    first_center.f[1] = 0.0f;
    second_center.f[1] = 0.0f;
    distance = squared_distance_between_xyz_points(first_center.f, second_center.f);
    if (!(distance <= first->overlap_radius + second->overlap_radius))
        return 0;
    else
        return 1;
}
