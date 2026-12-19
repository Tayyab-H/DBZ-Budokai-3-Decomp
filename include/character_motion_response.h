#ifndef DBZ3_CHARACTER_MOTION_RESPONSE_H
#define DBZ3_CHARACTER_MOTION_RESPONSE_H

#include <stdint.h>

int32_t is_special_character_motion_variant(const void *character_state);
float get_fixed_character_motion_duration(void *character_state);
int32_t try_begin_character_motion_response(
    void *character_state, const void *related_state, uint16_t transition_flags);
int32_t try_begin_character_motion_response_for_selector(
    void *character_state, const void *related_state,
    int32_t response_selector, uint16_t transition_flags);

#endif
