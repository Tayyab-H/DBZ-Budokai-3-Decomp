#include "m2c_prelude.h"
#include "collision_segment_geometry.h"
#include "vector_math.h"

extern s32 D_0051CD28[];

int collision_sphere_contact_from_overlap(
    f32 position[4], f32 normal[4], const CollisionSphereContactRecord *first,
    const void *unused_argument, const CollisionSphereContactRecord *second)
{
    f32 delta[4] __attribute__((aligned(16)));
    f32 distance;

    (void)unused_argument;
    if (D_0051CD28[0] == 0)
        return 0;
    {
        f32 *dst = delta;
        /* Original VU0 difference between the two sphere centers. */
        asm volatile {
            lqc2 vf1, 0(first)
            lqc2 vf2, 0(second)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
    }
    distance = squared_length_xyz(delta);
    if (!(distance <= first->overlap_radius + second->overlap_radius))
        return 0;
    normalize_vector3_in_place(delta);
    {
        f32 *source = delta;
        /* Original VU0 copy of the normalized contact direction. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(normal)
        }
    }
    scale_vector4(second->contact_radius, delta, delta);
    {
        f32 *source = delta;
        /* Original VU0 addition of the contact offset and second center. */
        asm volatile {
            lqc2 vf1, 0(source)
            lqc2 vf2, 0(second)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
    return 1;
}
