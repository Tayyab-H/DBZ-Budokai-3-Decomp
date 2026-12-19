#ifndef DBZ3_CHARACTER_SCRIPT_INPUT_EVALUATOR_H
#define DBZ3_CHARACTER_SCRIPT_INPUT_EVALUATOR_H

#include <stdint.h>

#include "character_animation_controller_state.h"

typedef struct CharacterScriptInputSelectionRequest {
    int32_t current_controller_matches;
    int32_t query_counter;
    int32_t previous_selected_mask;
    uint32_t allowed_mask;
} CharacterScriptInputSelectionRequest;

typedef struct CharacterScriptInputRollRequest {
    int32_t query_counter;
    int32_t state_value;
} CharacterScriptInputRollRequest;

typedef struct CharacterScriptInputRangeRequest {
    int32_t current_controller_matches;
    int32_t query_counter;
    int32_t character_value_1ad4;
    int32_t character_float_1ad8_as_int;
    int32_t character_float_1adc_as_int;
    int32_t related_value_1ad4;
    int32_t related_float_1adc_as_int;
} CharacterScriptInputRangeRequest;

typedef CharacterAnimationControllerState CharacterScriptInputSelectionState;

int32_t select_character_script_input_mask(
    void *character_script_context,
    const CharacterScriptInputSelectionRequest *request);

int32_t evaluate_character_script_input_roll(
    void *character_script_context,
    const CharacterScriptInputRollRequest *request);

int32_t evaluate_character_script_input_range(
    void *character_script_context,
    const CharacterScriptInputRangeRequest *request);

#endif
