#ifndef DBZ3_CHARACTER_ANIMATION_RANDOM_PROBABILITY_H
#define DBZ3_CHARACTER_ANIMATION_RANDOM_PROBABILITY_H

#include <stdint.h>

int32_t should_roll_character_animation_probability(void *character_state);
int32_t query_character_animation_random_probability(void *character_state);

#endif
