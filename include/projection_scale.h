#ifndef DBZ3_PROJECTION_SCALE_H
#define DBZ3_PROJECTION_SCALE_H

#include <stdint.h>

typedef struct ViewTransformRecord {
    float source_vector[4];          /* +0x00; transformed through the VU matrix */
    float vector_operand_10[4];       /* +0x10; subtracts source_vector xyz */
    float orientation[4];            /* +0x20; passed as a quaternion */
    float orientation_angle;          /* +0x30; negated before the angle helper */
    float vertical_fov_radians;       /* +0x34; read by the scale calculation */
    uint32_t flags;                  /* +0x38; bit 0 enables orientation refresh */
    uint32_t unknown_3c;             /* +0x3c */
} ViewTransformRecord;

typedef struct ProjectionScaleOutput {
    uint8_t unknown_00_to_3b[0x3c];
    float vertical_scale; /* +0x3c */
} ProjectionScaleOutput;

void compute_projection_scale_and_apply_view(ProjectionScaleOutput *output,
                                             ViewTransformRecord *view,
                                             float view_height);

#endif
