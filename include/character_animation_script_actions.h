#ifndef DBZ3_CHARACTER_ANIMATION_SCRIPT_ACTIONS_H
#define DBZ3_CHARACTER_ANIMATION_SCRIPT_ACTIONS_H

#include <stdint.h>

#include "script_vm.h"

uint32_t process_character_animation_slot_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t process_character_animation_slot_action_twin(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t select_character_animation_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t store_character_resource_selector_result(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t register_character_meta_control_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t set_character_animation_mode_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t set_character_animation_state_mode_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t reset_character_animation_track_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t register_character_play_thread_script_action(
    const uint32_t *action_state, ScriptVmContext *context);
void update_character_animation_play_thread(void *task_record);
uint32_t set_character_animation_rotation_angles_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t set_character_animation_rotation_component_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t apply_character_animation_state_parameter_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t set_character_animation_action_10_parameters(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t dispatch_character_state_action_zero_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t set_character_animation_state_11_direction_script_action(
    uint64_t unused_action_state, ScriptVmContext *context);

#endif
