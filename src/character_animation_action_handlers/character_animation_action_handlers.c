#include "character_animation_action_handlers.h"
#include "character_animation_condition.h"
#include "character_animation_value_delta.h"
#include "character_animation_value_clamp.h"

#include "character_animation_state.h"
#include "character_render_component_requests.h"
#include "character_resource_component_binding.h"
#include "render_state_helpers.h"
#include "character_script_runtime.h"
#include "render_data_context.h"

#include <stddef.h>
#include <stdint.h>

typedef char CharacterAnimationAction_argument_words_at_2c[
    (offsetof(CharacterAnimationActionCommandContext,
              argument_words_address) == 0x2c) ? 1 : -1];

/* Target 0x001C8860. Return the new slot context or the slot's pending file
 * request; the script action only triggers the request and ignores the value. */
extern void FUN_001d7cc0(void *character_state, int8_t mode);
extern void FUN_001e1bd0(void *character_state, int32_t selector_a,
                         int32_t selector_b);
extern void FUN_001e3550(void *character_state);
extern void reset_character_animation_event_state(void *character_state,
                                                   int32_t reset_mode);
extern void FUN_001dd680(void *character_state, int32_t completion_mode);
extern void FUN_00237000(int32_t callback_index, const void *arguments);
extern uint32_t apply_character_animation_distance_delta(
    float amount, void *character_state, uint32_t flags);

/* Target 0x001CF0A0. The first ABI argument is unused. Command words 0 and 1
 * select the transform flags and character state, respectively. */
int32_t set_character_animation_transform_flags_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    const uint32_t character_index = arguments[1];
    uint8_t *character_state =
        (uint8_t *)(uintptr_t)
            g_character_script_runtime_context_pointer_00470570->
                state_by_controller[character_index];

    *(uint32_t *)(void *)(character_state + 0x1864u) = arguments[0];
    set_character_animation_transform(character_state);
    apply_character_animation_constraint_transform(character_state, UINT32_MAX);
    return 1;
}

/* Target 0x001CF030. Apply constraint selection 2 to the chosen character
 * and its linked state, then turn its heading toward the linked direction. */
int32_t apply_character_animation_constraint_mode_2_and_heading(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    uint8_t *character_state = (uint8_t *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[0]];

    (void)unused;
    apply_character_animation_constraint_transform(character_state, 2);
    apply_character_animation_constraint_transform(
        *(void **)(void *)(character_state + 0x1354u), 2);
    update_character_animation_heading(1.0f, character_state, 0);
    return 1;
}

/* Target 0x001CF4F0. Preserve the character's selected render slot while
 * releasing the other render contexts and their component requests. */
int32_t release_unselected_character_render_contexts_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    uint8_t *character_state = (uint8_t *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[0]];
    const int32_t preserve_index = *(const int32_t *)(const void *)
        (character_state + 0xba8u);

    (void)unused;
    release_character_render_context_and_components(character_state,
                                                    preserve_index);
    return 1;
}

/* Target 0x001CF530. Release the selected render slot and its component
 * request, keeping the command's first word as the preserved slot index. */
int32_t release_character_render_slot_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    uint8_t *character_state = (uint8_t *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[1]];

    (void)unused;
    release_character_render_slot(character_state, (int32_t)arguments[0]);
    return 1;
}

/* Target 0x001CF570. Refresh the selected slot's request, then bind its
 * resource mappings using the opposite controller's character state. */
int32_t refresh_character_render_slot_for_peer_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);


/* Target 0x001CF690. Start loading or resolve the selected render slot. */
int32_t request_character_render_slot_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    uint8_t *character_state = (uint8_t *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[1]];

    (void)unused;
    (void)request_character_render_slot_resource(
        character_state, (int32_t)arguments[0]);
    return 1;
}

/* Target 0x001CF600. Configure one slot from its selected metadata and the
 * two command values, then ask the slot helper to queue any pending file read. */
int32_t configure_character_render_slot_request_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    const uint32_t slot_index = arguments[2];
    uint8_t *character_state = (uint8_t *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[3]];
    const uint32_t slot_metadata_offset = slot_index * 0x14u;
    const uint32_t metadata_table_address =
        *(volatile uint32_t *)(void *)(character_state + 0x1cf8u);
    const int16_t selected_meta_index = *(volatile int16_t *)(uintptr_t)
        (slot_metadata_offset + metadata_table_address + 0xd6u);

    (void)unused;
    (void)create_character_render_slot_resource_context(
        character_state, (int32_t)slot_index, selected_meta_index,
        (int32_t)arguments[1], (int32_t)arguments[0]);
    (void)queue_character_render_slot_component_file_request_if_idle(
        character_state, (int32_t)slot_index);
    return 1;
}

/* Target 0x001CF7B0. Set the shared condition flag, then dispatch mode 3
 * when enabled or mode 4 when disabled for controller zero. */
int32_t set_character_animation_condition_mode_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);


/* Target 0x001CF850. Set the shared character index, check condition mode 2,
 * then record animation status event 7 for controller zero. */
int32_t set_character_animation_condition_index_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);


/* Target 0x001CF8B0. Set render-feature bit 2 when command word 0 is zero;
 * clear it for any nonzero command value. */
int32_t set_render_feature_bit_2_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);


/* Target 0x001CE030. Convert command word 0 to float and pass it with the
 * selected character state and command word 1 to the shared value updater. */
int32_t apply_character_animation_value_delta_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[2]];

    (void)unused;
    apply_character_animation_value_delta((float)(int32_t)arguments[0],
                                          character_state, arguments[1]);
    return 1;
}

/* Target 0x001CD7A0. Reset the animation value, derive its category, and
 * return the script-action success value. */
int32_t reset_character_animation_value_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[0]];

    (void)unused;
    *(uint32_t *)((uint8_t *)character_state + 0x17e4u) = 0;
    clamp_character_animation_value_category(character_state);
    FUN_001d7cc0(character_state, 0);
    return 1;
}

/* Target 0x001CD700. Dispatch the shared character pair through callback 6. */
int32_t dispatch_current_character_pair_through_callback_6(void)
{
    volatile uint8_t *render_data = g_render_data_base;
    uint32_t character_pair[2];

    character_pair[0] =
        *(volatile uint32_t *)(void *)(render_data + 0x8934u);
    character_pair[1] =
        *(volatile uint32_t *)(void *)(render_data + 0x8938u);
    FUN_00237000(6, character_pair);
    return 1;
}

/* Target 0x001CD6A0. Apply the two command values to the selected character. */
int32_t configure_character_animation_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[2]];

    (void)unused;
    FUN_001e1bd0(character_state, (int32_t)arguments[1],
                 (int32_t)arguments[0]);
    FUN_001e3550(character_state);
    return 1;
}

/* Target 0x001CD850. Reset animation event state, then clear its mode state. */
int32_t reset_character_animation_event_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[0]];

    (void)unused;
    reset_character_animation_event_state(character_state, 1);
    FUN_001d7cc0(character_state, 0);
    return 1;
}

/* Target 0x001CD8B0. Run completion mode 1 on the selected character. */
int32_t complete_character_animation_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[0]];

    (void)unused;
    FUN_001dd680(character_state, 1);
    return 1;
}

/* Target 0x001CDF80. Apply the negated command distance to the selected character. */
int32_t apply_negative_animation_distance_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context)
{
    const uint32_t *arguments = (const uint32_t *)(uintptr_t)
        command_context->argument_words_address;
    void *character_state = (void *)(uintptr_t)
        g_character_script_runtime_context_pointer_00470570->state_by_controller[
            arguments[1]];
    const int32_t negative_delta = (int32_t)(0u - arguments[0]);

    (void)unused;
    (void)apply_character_animation_distance_delta(
        (float)negative_delta, character_state, 0);
    return 1;
}
