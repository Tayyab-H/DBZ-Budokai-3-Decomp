#ifndef DBZ3_CHARACTER_ANIMATION_VALUE_DELTA_H
#define DBZ3_CHARACTER_ANIMATION_VALUE_DELTA_H

#include <stdint.h>

int32_t apply_character_animation_value_delta(
    float amount, void *character_state, uint32_t flags);

#endif
