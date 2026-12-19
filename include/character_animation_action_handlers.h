#ifndef DBZ3_CHARACTER_ANIMATION_ACTION_HANDLERS_H
#define DBZ3_CHARACTER_ANIMATION_ACTION_HANDLERS_H

#include <stdint.h>

typedef struct CharacterAnimationActionCommandContext {
    uint8_t reserved_00_2c[0x2c];
    uint32_t argument_words_address;
} CharacterAnimationActionCommandContext;

int32_t set_character_animation_transform_flags_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t apply_character_animation_constraint_mode_2_and_heading(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t release_unselected_character_render_contexts_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t release_character_render_slot_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t refresh_character_render_slot_for_peer_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t request_character_render_slot_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t configure_character_render_slot_request_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t set_character_animation_condition_mode_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t set_character_animation_condition_index_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t set_render_feature_bit_2_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t apply_character_animation_value_delta_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t reset_character_animation_value_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t dispatch_current_character_pair_through_callback_6(void);
int32_t configure_character_animation_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t reset_character_animation_event_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t complete_character_animation_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);
int32_t apply_negative_animation_distance_from_command(
    void *unused, const CharacterAnimationActionCommandContext *command_context);

#endif
