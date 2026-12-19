#ifndef DBZ3_CHARACTER_ANIMATION_ACTION_PREDICATE_H
#define DBZ3_CHARACTER_ANIMATION_ACTION_PREDICATE_H

#include <stdint.h>

int32_t is_character_animation_action_eligible(void *character_state);
int32_t query_character_animation_action_eligibility(void *character_state);

#endif
