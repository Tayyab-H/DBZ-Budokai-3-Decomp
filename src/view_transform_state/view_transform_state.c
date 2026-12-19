/* Initialize the 0x40-byte view/transform parameter record at 0x0012DE80. */
#include <stdint.h>
#include <math.h>

#include "view_transform_state.h"
#include "motion_object.h"
#include "vu_matrix_state.h"

extern void compose_transform_vector_in_vu_matrix(const void *vector);

extern float tanf_0011f5a8(float);

void initialize_view_transform_parameters(uint32_t *record)
{
    record[0] = 0;
    record[1] = 0;
    record[2] = 0;
    record[3] = 0x3f800000u;
    record[4] = 0;
    record[5] = 0;
    record[6] = 0xbf800000u;
    record[7] = 0x3f800000u;
    record[12] = 0;
    record[13] = 0x3f490fdbu;
    record[14] = 0;
    record[8] = 0;
    record[9] = 0x3f800000u;
    record[10] = 0;
    record[11] = 0;
}

/* Compute viewport-height/(2*tan(vertical_fov/2)), then apply the view. */
void compute_projection_scale_and_apply_view(ProjectionScaleOutput *output,
                                             ViewTransformRecord *view,
                                             float view_height)
{
    float half_angle_tangent = tanf_0011f5a8(0.5f * view->vertical_fov_radians);

    output->vertical_scale = view_height / (2.0f * half_angle_tangent);
    build_view_transform_vu_state(view);
}


/* Build the view's inverse orientation/translation in the active VU matrix. */
void build_view_transform_vu_state(ViewTransformRecord *view);



/* Refresh the +0x20 quaternion from the vector difference at +0x10 and +0. */
void refresh_view_transform_orientation(ViewTransformRecord *view);



/* Transform an input direction and add its xyz to the record's first two rows. */
int transform_view_direction_and_accumulate(ViewTransformRecord *view,
                                            const float direction[4]);

