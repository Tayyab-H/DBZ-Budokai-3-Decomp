#include "collision_segment_geometry.h"

#include "vector_math.h"

#include <stdint.h>

extern uint32_t collision_segment_scene_enabled(void);


extern void copy_collision_xyz(float output[4], const float input[4]);


/* Target 0x001FB880. Project the point onto the segment, then measure the
 * projected point when its X and Z coordinates lie within the segment bounds.
 * Otherwise return the nearer endpoint distance. The collision-scene gate and
 * the target's exact VU/scalar operation boundary behavior are preserved. */
float collision_point_segment_distance(const float point[4],
                                       const float segment_start[4],
                                       const float segment_end[4]);


/* Target 0x001FC820. The third record contains a center float4 followed by a
 * radius at +0x10. */
int collision_segment_intersects_sphere_bound(
    const float segment_start[4], const float segment_end[4],
    const CollisionSphereBound *sphere)
{
    float distance;

    if (*(const volatile uint32_t *)(uintptr_t)0x0051CD28u == 0)
        return 0;

    distance = collision_point_segment_distance(
        sphere->center, segment_start, segment_end);
    {
        int result = 1;
        if (distance <= sphere->radius)
            result = 0;
        return result ^ 1;
    }
}

/* Target 0x001FD0A0. On an accepted pair, return the normalized center delta
 * and the second record's contact-radius point. The target compares squared
 * center distance directly with the sum of +0x14 fields; preserve that unit
 * mismatch rather than silently replacing it with a conventional test. */
int collision_sphere_contact_from_overlap(
    float position[4], float normal[4],
    const CollisionSphereContactRecord *first,
    const void *unused_argument,
    const CollisionSphereContactRecord *second);


/* Target 0x001FD180. Compare two float4 centers in XZ only, then compare the
 * squared distance directly against the sum of their +0x14 bounds. */
int collision_sphere_bounds_overlap_xz(
    const CollisionSphereOverlapRecord *first,
    const CollisionSphereOverlapRecord *second);

