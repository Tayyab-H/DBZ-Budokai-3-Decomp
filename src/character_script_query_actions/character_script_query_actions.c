#include "character_script_query_actions.h"

#include "character_animation_state.h"
#include "character_animation_selector_count.h"
#include "character_health_delta.h"
#include "character_render_selector_query.h"
#include "character_render_slot_status.h"
#include "character_script_runtime.h"
#include "collision_height_query.h"

/* Target 0x001CDC30. Argument 0 is the character-state index. */
uint32_t query_character_collision_height_difference(
    uint64_t unused_action_state, ScriptVmContext *context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        context->registers[0][11];
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->
            state_by_controller[arguments[0]];
    const uint8_t *state = (const uint8_t *)character_state;
    float collision_height;

    (void)unused_action_state;
    collision_height = query_collision_height(
        *(const float *)(const void *)(state + 0x650u),
        *(const float *)(const void *)(state + 0x658u), 0);
    *(float *)(void *)((uint8_t *)context + 0x40u) =
        *(const float *)(const void *)(state + 0x44u) - collision_height;
    return 1;
}

/* Target 0x001CDD20. Argument 0 is the character-state index. */
uint32_t update_and_store_character_forward_vector(
    uint64_t unused_action_state, ScriptVmContext *context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        context->registers[0][11];
    uint8_t *character_state = (uint8_t *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->
            state_by_controller[arguments[0]];

    (void)unused_action_state;
    update_character_animation_forward_vector(character_state);
    *(float *)(void *)((uint8_t *)context + 0x40u) =
        *(const float *)(const void *)(character_state + 0x124u);
    return 1;
}

/* Target 0x001CDFD0. Arguments are signed health amount, character index. */
uint32_t apply_negative_character_health_delta_action(
    uint64_t unused_action_state, ScriptVmContext *context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        context->registers[0][11];
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->
            state_by_controller[arguments[1]];
    const int32_t negative_delta = (int32_t)(0u - arguments[0]);

    (void)unused_action_state;
    context->registers[0][0] = (uint32_t)apply_character_health_delta(
        character_state, negative_delta, 0);
    return 1;
}

/* Target 0x001CE080. Arguments are signed health amount, flags, state index. */
uint32_t apply_character_health_delta_with_action_gates(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CE110. Select the current character's render-resource value;
 * a special metadata selector may suppress its signed-byte fallback. */
uint32_t query_character_render_resource_value_action(
    uint64_t unused_action_state, ScriptVmContext *context);


/* Target 0x001CF760. Store the selected character slot's readiness/status
 * value in VM word 0. */
uint32_t query_character_render_slot_status_action(
    uint64_t unused_action_state, ScriptVmContext *context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        context->registers[0][11];
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[1]];

    (void)unused_action_state;
    context->registers[0][0] =
        character_render_slot_status(character_state,
                                     (int32_t)arguments[0]);
    return 1;
}
