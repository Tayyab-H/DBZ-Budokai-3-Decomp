#ifndef DBZ3_VIEW_TRANSFORM_STATE_H
#define DBZ3_VIEW_TRANSFORM_STATE_H

#include "projection_scale.h"

#include "vu_matrix_rotation.h"

void initialize_view_transform_parameters(uint32_t *record);
void build_view_transform_vu_state(ViewTransformRecord *view);
void refresh_view_transform_orientation(ViewTransformRecord *view);
int transform_view_direction_and_accumulate(ViewTransformRecord *view,
                                            const float direction[4]);

#endif
