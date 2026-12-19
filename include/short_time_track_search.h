#ifndef DBZ3_SHORT_TIME_TRACK_SEARCH_H
#define DBZ3_SHORT_TIME_TRACK_SEARCH_H

#include <stdint.h>

#include "motion_resource_index_state.h"

int32_t find_short_time_track_segment(float time, const void *track,
                                      int32_t cursor);
int8_t sample_short_time_track_value(float time, const void *timeline,
                                     int32_t track_index);
void update_short_time_track_sample_state(MotionResourceIndexState *sample_state);
#endif
