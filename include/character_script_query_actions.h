#ifndef DBZ3_CHARACTER_SCRIPT_QUERY_ACTIONS_H
#define DBZ3_CHARACTER_SCRIPT_QUERY_ACTIONS_H

#include <stdint.h>

#include "script_vm.h"

uint32_t query_character_collision_height_difference(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t update_and_store_character_forward_vector(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t apply_negative_character_health_delta_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t apply_character_health_delta_with_action_gates(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t query_character_render_resource_value_action(
    uint64_t unused_action_state, ScriptVmContext *context);
uint32_t query_character_render_slot_status_action(
    uint64_t unused_action_state, ScriptVmContext *context);

#endif
