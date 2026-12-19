#ifndef DBZB3_TRANSFORM_BOUNDS_H
#define DBZB3_TRANSFORM_BOUNDS_H

#include <stddef.h>
#include <stdint.h>

typedef struct TransformBounds {
    uint8_t unknown_00[0x20];
    float unknown_20;
    float unknown_24;
    uint8_t unknown_28[8];
    float scale_x_30;
    float scale_y_34;
    float scale_z_38;
} TransformBounds;

typedef char TransformBounds_scale_x_at_0x30[
    (offsetof(TransformBounds, scale_x_30) == 0x30) ? 1 : -1];
typedef char TransformBounds_size_is_0x3c[
    (sizeof(TransformBounds) == 0x3c) ? 1 : -1];

/* Returns nonzero when the scaled position/radius test rejects the record. */
int32_t is_transform_position_rejected_by_bounds(
    const TransformBounds *bounds_or_default,
    const float position[4],
    float radius);

#endif
