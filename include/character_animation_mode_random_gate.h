#ifndef DBZ3_CHARACTER_ANIMATION_MODE_RANDOM_GATE_H
#define DBZ3_CHARACTER_ANIMATION_MODE_RANDOM_GATE_H

#include <stdint.h>

int32_t roll_character_animation_mode_gate(
    void *character_state, int32_t selector_mode);
int32_t query_character_animation_mode_gate(
    void *character_state, int32_t selector_mode);
int32_t roll_linked_character_animation_gate(void *character_state);
int32_t query_linked_character_animation_gate(void *character_state);
int32_t roll_character_animation_mode_rate_gate(void *character_state);
int32_t query_character_animation_mode_rate_gate(void *character_state);
int32_t classify_character_relative_side(void *character_state);
int32_t query_character_relative_side(void *character_state);

#endif
