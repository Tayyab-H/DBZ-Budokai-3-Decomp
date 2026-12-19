#ifndef DBZ3_CHARACTER_AUDIO_RESOURCE_REQUEST_H
#define DBZ3_CHARACTER_AUDIO_RESOURCE_REQUEST_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterAudioResourceRequestRecord {
    float route_gain_factor_00;
    float route_gain_multiplier_04;
    int32_t resource_state_08;
    int32_t transition_state_0c;
    uint32_t flags_10;
    int16_t category_14;
    int16_t selection_16;
    float transition_value_18;
    uint32_t unknown_1c;
} CharacterAudioResourceRequestRecord;

/* Task payload at 0x30..0x43, observed in the ADX route fade callback and
 * dispatcher. The names reflect the values stored there; the scheduler's
 * wider TCB layout and original source types remain unresolved. */
typedef struct CharacterAudioFadeTaskContext {
    uint8_t reserved_00[0x30];
    CharacterAudioResourceRequestRecord *request_record_30;
    float route_gain_factor_34;
    float destination_gain_38;
    float elapsed_3c;
    float duration_40;
} CharacterAudioFadeTaskContext;
typedef char CharacterAudioFadeTaskContext_size_must_be_0x44[
    (sizeof(CharacterAudioFadeTaskContext) == 0x44u) ? 1 : -1];

typedef char CharacterAudioResourceRequestRecord_size_must_be_0x20[
    (sizeof(CharacterAudioResourceRequestRecord) == 0x20u) ? 1 : -1];
typedef char CharacterAudioResourceRequestRecord_gain_factor_offset[
    (offsetof(CharacterAudioResourceRequestRecord, route_gain_factor_00) ==
     0x00u) ? 1 : -1];
typedef char CharacterAudioResourceRequestRecord_gain_multiplier_offset[
    (offsetof(CharacterAudioResourceRequestRecord, route_gain_multiplier_04) ==
     0x04u) ? 1 : -1];
typedef char CharacterAudioResourceRequestRecord_transition_state_offset[
    (offsetof(CharacterAudioResourceRequestRecord, transition_state_0c) ==
     0x0cu) ? 1 : -1];
typedef char CharacterAudioResourceRequestRecord_transition_value_offset[
    (offsetof(CharacterAudioResourceRequestRecord, transition_value_18) ==
     0x18u) ? 1 : -1];

/* Tables referenced by the request configuration and action dispatchers.
 * Their broader ownership and original source-level names remain unresolved. */
extern const int32_t
    g_character_audio_resource_selection_counts_0044f4e0[];
extern const int32_t * const
    g_character_audio_resource_keys_by_category_0044f2d0[];
extern volatile float g_audio_gain_parameter_004e0610;
extern volatile float g_audio_gain_parameter_004e0614;
extern volatile float g_audio_gain_parameter_004e0618;
extern volatile uint32_t * volatile
    g_character_audio_fade_resource_table_0044f494;
extern const uint32_t g_character_audio_variant_table_00469d10[];

typedef struct CharacterAnimationActionMapEntry {
    int32_t action_id;
    int32_t minimum_character_selection;
    int32_t action_class;
} CharacterAnimationActionMapEntry;

extern const CharacterAnimationActionMapEntry
    g_character_animation_action_map_004693c0[];

void reset_character_audio_resource_request_state(
    CharacterAudioResourceRequestRecord *record);
void reset_character_audio_resource_requests(int32_t reset_all);
void reset_character_audio_route_gains(int32_t reset_all);
void initialize_character_audio_resource_requests(void);
void teardown_character_audio_resource_requests(void);
void dispatch_character_audio_fade_resource(uint32_t resource_key);
void update_character_audio_fade_task(CharacterAudioFadeTaskContext *task);
void configure_character_audio_fade_task(uint32_t destination_gain_bits,
                                         uint32_t duration_bits,
                                         CharacterAudioResourceRequestRecord *record);
int32_t select_character_audio_variant_and_request(
    int32_t variant_index, int32_t requested_selection);
void configure_pending_character_audio_route_fade(void);
void dispatch_character_audio_fade_mode(int32_t mode);
void clear_character_audio_stop_check_task(void);
void retire_character_audio_stop_check_task(void);
void register_character_audio_stop_check_task(void);
void clear_completed_character_audio_requests(void);
void configure_character_audio_resource_request(
    CharacterAudioResourceRequestRecord *record,
    int32_t category, int32_t selection, int32_t route_index);
void begin_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record,
    int32_t category, int32_t selection, int32_t route_index);
void advance_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record);
void update_character_audio_resource_transition_routes(int32_t mode);
void set_character_audio_resource_gain(
    float gain_factor, CharacterAudioResourceRequestRecord *record);

void dispatch_character_animation_action(void *character_state,
                                         int32_t action_id);
void dispatch_character_animation_resource_event(
    void *character_state, int32_t event_value);

#endif
