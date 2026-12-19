#ifndef DBZ3_CHARACTER_ANIMATION_DISTANCE_DELTA_H
#define DBZ3_CHARACTER_ANIMATION_DISTANCE_DELTA_H

#include <stdint.h>

uint32_t apply_character_animation_distance_delta(
    float amount, void *character_state, uint32_t flags);

#endif
