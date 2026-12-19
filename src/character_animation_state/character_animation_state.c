#include "character_resource_cache.h"
#include "character_model_resource.h"
#include "character_animation_state.h"
#include "character_audio_resource_request.h"
#include "character_auxiliary_resources.h"
#include "character_component_state.h"
#include "character_motion_constraints.h"
#include "motion_object.h"
#include "vu_matrix_rotation.h"
#include "vu_matrix_state.h"
#include "short_time_track_search.h"
#include "render_data_context.h"

#include <stdint.h>
#include <string.h>

extern void FUN_001e7070(void *animation_state, int32_t selector);
extern const uint8_t g_animation_variant_definition_data[];

typedef char CharacterResourceCacheRecord_motion_binding_must_match[
    (offsetof(CharacterResourceCacheRecord, motion_object_storage) ==
     offsetof(CharacterMotionMatrixBinding, motion_object)) ? 1 : -1];

/* Target 0x001E5C10. Bind an embedded animation record to its parent object
 * and store the record's index within that object's pair of animation slots. */
void set_character_animation_parent_and_index(
    void *animation_state, void *character_object, int32_t animation_index)
{
    uint8_t *state = (uint8_t *)animation_state;

    *(uint32_t *)(void *)(state + 0x568u) =
        (uint32_t)(uintptr_t)character_object;
    *(uint32_t *)(void *)(state + 0x548u) = (uint32_t)animation_index;
}

extern void FUN_001d9eb0(void *object, uint16_t event_id);
extern void FUN_001f9840(int16_t count, void *event_ids,
                         uint32_t object_index);
extern void FUN_002470b0(uint16_t event_id, void *object);
extern int32_t FUN_002376b0(uint32_t animation_definition);
extern void FUN_001e57c0(int32_t operation, int32_t animation_slot,
                         const uint32_t operation_data[5]);

/* ELF data tables at 0x00447450 and 0x00447440, respectively. */
extern const uint32_t g_character_animation_name_groups[];

extern int32_t read_animation_i32(const uint8_t *state, uint32_t offset);


extern uint32_t read_animation_u32(const uint8_t *state, uint32_t offset);


extern int16_t read_animation_i16(const uint8_t *state, uint32_t offset);


extern uint16_t read_animation_u16(const uint8_t *state, uint32_t offset);


extern int8_t read_animation_i8(const uint8_t *state, uint32_t offset);


extern float read_animation_f32(const uint8_t *state, uint32_t offset);


/* Keep the target's fourth-row VU transfer and incoming-register restoration. */
extern asm void write_animation_offset_into_matrix(
    void *matrix, const void *offset);


/* Target 0x001E5040. Resolve the selected transform matrix, rotate its active
 * VU basis by the animation phase, and apply the selected offset/flag edits. */
void set_character_animation_transform(void *character_animation_state);


extern uint32_t read_motion_object_parameter_word(const MotionObject *motion,
                                                  int32_t slot);


extern void write_motion_object_parameter_word(MotionObject *motion,
                                               int32_t slot,
                                               uint32_t value);


extern uint32_t read_mapped_motion_parameter(
    const MotionObject *motion, const CharacterModelResource *resource,
    uint32_t resource_index_offset);


extern void restore_mapped_motion_parameter(
    MotionObject *motion, const CharacterModelResource *resource,
    uint32_t resource_index_offset, uint32_t value);


/* Target 0x001E4FA0. Refresh selected embedded constraint positions and,
 * when bit 0 is set, publish the resulting vectors into the character object. */
void apply_character_animation_constraint_transform(
    void *character_object, uint32_t selection_mask);


/* Target 0x001D0A20. Reset changed event context and advance time callbacks. */
void update_character_animation_event_records(
    float animation_time, void *event_record_state,
    const void *animation_context);


/* Target 0x001CFAD0. Pick the first enabled type-1 event from a new context. */
void select_initial_animation_event_id(void *event_record_state,
                                       const void *animation_context);


/* Target 0x001E8290. Resolve the selected resource and rebind motion state. */
int32_t refresh_character_animation_resource_binding(
    void *character_animation_state);


extern int is_character_animation_track_valid(
    const MotionResourceIndexState *sample_state, uint32_t selector);


/* Target 0x001E6E90. Recompute the active state mask for one animation mode. */
void update_character_animation_state_mask(void *character_animation_state,
                                           int32_t requested_mode);


/* Target 0x001E7070. Select the animation/resource record for one variant. */
void select_character_animation_variant(void *character_animation_state,
                                        int32_t requested_variant);


/* Target 0x001E80B0. Select the sequence record for the stored animation ID. */
void select_character_animation_sequence(void *character_animation_state);


/* Target 0x001E7F00. Reinitialize the event and timing state for one sequence. */
void reset_character_animation_playback(void *character_animation_state);


extern void advance_animation_track_clock(uint8_t *state,
                                          const uint8_t *motion_data,
                                          uint32_t selector_offset,
                                          uint32_t clock_offset,
                                          float frame_delta,
                                          int32_t preserve_terminal_state);


/* Target 0x001E7BE0. Advance the main and two auxiliary animation clocks. */
void advance_character_animation_frame_state(
    void *character_animation_state, int32_t preserve_terminal_state);


/* Target 0x001E5AD0. Reset one embedded character animation state. */
void initialize_character_animation_state(void *animation_state);


/* Target 0x001E73C0. Clear track fields only when byte +0x66C is zero. */
void reset_character_animation_track_selection(void *animation_state)
{
    uint8_t *state = (uint8_t *)animation_state;

    if ((int8_t)state[0x66c] == 0) {
        *(int32_t *)(void *)(state + 0x640) = -1;
        *(uint32_t *)(void *)(state + 0x644) = 0;
        *(uint32_t *)(void *)(state + 0x648) = 0;
    }
}

/* Target 0x001E7240. Refresh the selected track and blend its current sample. */
void update_character_animation_track(void *character_animation_state);


/* Target 0x001E73E0. Request a group-0 track and transfer its matrix records. */
void select_character_animation_track(void *character_animation_state,
                                      uint32_t requested_track,
                                      uint32_t opaque_state_value);


/* Target 0x001E7180. Advance the selected track request to its terminal frame. */
void advance_character_animation_track_request(void *character_animation_state);


/* Target 0x001E74F0. Advance one character animation playback record. */
void update_character_animation_playback(void *character_animation_state);

