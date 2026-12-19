#ifndef DBZB3_COLLISION_SEGMENT_GEOMETRY_H
#define DBZB3_COLLISION_SEGMENT_GEOMETRY_H

typedef struct CollisionSphereBound {
    float center[4];
    float radius;
} CollisionSphereBound;

typedef struct CollisionSphereContactRecord {
    float center[4];
    float contact_radius;       /* +0x10 */
    float overlap_radius;       /* +0x14 */
} CollisionSphereContactRecord;

typedef struct CollisionSphereOverlapRecord {
    float center[4];
    float unknown_10;
    float overlap_radius;       /* +0x14 */
} CollisionSphereOverlapRecord;

float collision_point_segment_distance(const float point[4],
                                       const float segment_start[4],
                                       const float segment_end[4]);
int collision_segment_intersects_sphere_bound(
    const float segment_start[4], const float segment_end[4],
    const CollisionSphereBound *sphere);
int collision_sphere_contact_from_overlap(
    float position[4], float normal[4],
    const CollisionSphereContactRecord *first,
    const void *unused_argument,
    const CollisionSphereContactRecord *second);
int collision_sphere_bounds_overlap_xz(
    const CollisionSphereOverlapRecord *first,
    const CollisionSphereOverlapRecord *second);

#endif
