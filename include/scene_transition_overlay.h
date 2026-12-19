#ifndef DBZ3_SCENE_TRANSITION_OVERLAY_H
#define DBZ3_SCENE_TRANSITION_OVERLAY_H

#include <stdint.h>

void render_scene_transition_overlay(const void *resource_header,
                                     int32_t vertical_selection,
                                     const float center_offset[2],
                                     const float overlay_size[2]);

#endif
