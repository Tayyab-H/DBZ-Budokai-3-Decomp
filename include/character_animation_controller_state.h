#ifndef DBZ3_CHARACTER_ANIMATION_CONTROLLER_STATE_H
#define DBZ3_CHARACTER_ANIMATION_CONTROLLER_STATE_H

#include <stddef.h>
#include <stdint.h>

/* Per-controller row at 0x0058BBB0 + controller_index * 0xC0.
 * Field names retain offsets where their purpose is not established. */
typedef struct CharacterAnimationControllerState {
    uint32_t unknown_00;
    uint32_t animation_sequence_table_04;
    /* Descriptor pointer for animation; input code also consumes this word as
     * its retry/configuration context. The shared purpose is unresolved. */
    uint32_t animation_descriptor_08;
    uint8_t opaque_0c_13[8];
    uint8_t unknown_14;
    int8_t animation_sequence_15;
    int8_t animation_cursor_16;
    int8_t next_animation_sequence_17;
    float animation_timer_18;
    int16_t action_stage_1c;
    int16_t selected_callback_selector_1e;
    uint8_t opaque_20_21[2];
    int16_t animation_length_22;
    uint8_t unknown_24;
    int8_t prior_action_25;
    uint8_t adjustment_pending_26;
    int8_t playback_phase_27;
    float event_timer_28;
    uint32_t unknown_2c;
    uint32_t unknown_30;
    int8_t previous_action_34;
    uint8_t range_update_pending_35;
    uint8_t timed_flag_36;
    uint8_t event_flag_37;
    uint8_t flag_38;
    uint8_t flag_39;
    int16_t linked_event_id_3a;
    int16_t query_counter_3c;
    int16_t word_3e;
    int16_t allowed_mask_40;
    int8_t mode_sentinel_42;
    uint8_t unknown_43;
    uint32_t condition_script_cursor_44;
    uint32_t unknown_48;
    float timer_4c;
    float timer_50;
    float timer_54;
    int16_t counter_58;
    int16_t counter_5a;
    int16_t counter_5c;
    int16_t ring_read_5e;
    int16_t ring_write_60;
    int16_t event_ring_62[32];
    uint8_t comparison_result_a2;
    int8_t rate_scale_a3;
    int8_t rate_scale_a4;
    uint8_t opaque_a5;
    int16_t status_value_a6;
    int16_t status_value_a8;
    uint8_t action_edge_aa;
    uint8_t opaque_ab;
    float timer_ac;
    float timer_b0;
    uint8_t opaque_b4;
    uint8_t character_flag_b5;
    uint8_t opaque_b6_bb[6];
    int16_t selector_bc;
    int16_t interval_be;
} CharacterAnimationControllerState;

typedef char CharacterAnimationControllerState_size_check[
    (sizeof(CharacterAnimationControllerState) == 0xc0) ? 1 : -1];
typedef char CharacterAnimationControllerState_query_counter_offset_check[
    (offsetof(CharacterAnimationControllerState, query_counter_3c) == 0x3c)
        ? 1 : -1];
typedef char CharacterAnimationControllerState_event_ring_offset_check[
    (offsetof(CharacterAnimationControllerState, event_ring_62) == 0x62)
        ? 1 : -1];
typedef char CharacterAnimationControllerState_callback_selector_offset_check[
    (offsetof(CharacterAnimationControllerState,
              selected_callback_selector_1e) == 0x1e) ? 1 : -1];
typedef char CharacterAnimationControllerState_condition_cursor_offset_check[
    (offsetof(CharacterAnimationControllerState, condition_script_cursor_44) ==
     0x44) ? 1 : -1];
typedef char CharacterAnimationControllerState_selector_offset_check[
    (offsetof(CharacterAnimationControllerState, selector_bc) == 0xbc)
        ? 1 : -1];

#ifndef DBZ3_ADDR_CHARACTER_ANIMATION_CONTROLLER_STATES
#define DBZ3_ADDR_CHARACTER_ANIMATION_CONTROLLER_STATES 0x0058bbb0u
#endif

#define character_animation_controller_state(index) \
    ((CharacterAnimationControllerState *)(uintptr_t)( \
        DBZ3_ADDR_CHARACTER_ANIMATION_CONTROLLER_STATES + \
        (uint32_t)(index) * 0xc0u))

#endif
