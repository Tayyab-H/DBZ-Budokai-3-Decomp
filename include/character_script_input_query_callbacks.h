#ifndef DBZ3_CHARACTER_SCRIPT_INPUT_QUERY_CALLBACKS_H
#define DBZ3_CHARACTER_SCRIPT_INPUT_QUERY_CALLBACKS_H

#include <stdint.h>

int32_t query_character_script_input_low_mask(void *character_state);
int32_t query_character_script_input_roll(void *character_state);
int32_t query_character_script_input_disabled_a(void *character_state);
int32_t query_character_script_input_disabled_b(void *character_state);
int32_t query_character_script_input_range(void *character_state);
int32_t query_character_script_input_mask_with_mode_override(
    void *character_state,
    int16_t requested_mask);

#endif
