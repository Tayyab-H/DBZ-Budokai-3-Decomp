#ifndef DBZ3_CHARACTER_ANIMATION_STATE_H
#define DBZ3_CHARACTER_ANIMATION_STATE_H

#include <stdint.h>

typedef void (*CharacterAnimationTimeCallback)(float previous_time,
                                               float next_time);
typedef void (*CharacterAnimationEventGroupCallback)(
    float previous_time, float next_time, const void *event_group);
typedef union CharacterAnimationCallback {
    CharacterAnimationTimeCallback time;
    CharacterAnimationEventGroupCallback event_group;
} CharacterAnimationCallback;

typedef struct CharacterAnimationTransitionRule {
    int32_t selector_key;
    int32_t minimum_index;
    int32_t result;
} CharacterAnimationTransitionRule;

/* Thirteen selector/minimum/result triples followed by a -1 sentinel at
 * target address 0x004693C0. */
extern const CharacterAnimationTransitionRule
    g_character_animation_transition_rules[];
/* Three rows of four character codes at target address 0x00469468. */
extern const uint8_t g_character_animation_variant_group_ids[3][4];
/* Shared variant-definition table at ELF address 0x00447450. */
extern const uint8_t g_animation_variant_definition_data[];

/* Target strings used as motion-factory keys by 0x001E8290. */
extern const char g_motion_factory_key_sowdcase[]; /* ELF 0x00469650 */
extern const char g_motion_factory_key_sowd[];     /* ELF 0x00469660 */
extern const char g_motion_factory_key_rmarm[];    /* ELF 0x00469668 */
extern const char g_motion_factory_key_jet[];      /* ELF 0x00469670 */
extern const char g_motion_factory_key_game[];     /* ELF 0x00469678 */
extern const char g_motion_factory_key_camera[];   /* ELF 0x00469680 */
extern const char g_character_animation_se_play_task_name[]; /* 0x004695B8 */
extern const char g_character_hyper_control_task_name[]; /* 0x004695A0 */
void update_character_se_play_task(void *task_record);
extern const CharacterAnimationCallback
    g_character_animation_callbacks[]; /* ELF table 0x004692E0 */
extern void * volatile g_current_character_animation_event_records; /* 0x00470588 */
/* Pointer word at 0x0047091C; the pointed-to status block has selector fields
 * at offsets +0x32..+0x3C. */
extern volatile uint8_t * volatile g_character_animation_status_context;

int32_t refresh_character_animation_resource_binding(
    void *animation_state);
void select_character_animation_variant(void *animation_state,
                                        int32_t requested_index);
void refresh_character_animation_binding_if_ready(void *character_state);
float measure_maximum_context_planar_distance(void *reference_object);
void update_character_contact_query_state(
    void *character_object, int32_t update_response_state);
void snapshot_character_animation_cached_state(void *animation_state);
void *copy_animation_state_block_to_adjacent_backup(void *source_block);
void snapshot_character_animation_phase_values(void *animation_state);
void update_character_animation_forward_vector(void *animation_state);
void update_character_animation_heading(float amount,
                                        void *animation_state,
                                        int32_t skip_pivot_compensation);
void pull_character_pair_toward_spacing_threshold(void);
void build_character_animation_matrix(void *animation_state,
                                      void *optional_matrix_destination);
void update_character_animation_linked_state(void *animation_state);
void update_character_animation_controller_state(void *character_state);
void update_character_animation_pair_state(void *character_state);
void advance_character_frame_state_with_unit_scale(
    void *character_state, int32_t preserve_terminal_state);
void reset_character_animation_request_state(void *character_state);
void request_character_animation_event_action(void *character_state);
void release_character_animation_pending_request(void *character_state);
void begin_character_animation_command_52_if_idle(void *character_state);
void finalize_character_animation_request(void *character_state);
void register_character_se_play_task(void *character_state);
void update_character_animation_playback(void *character_animation_state);
void ease_character_animation_linked_spacing(void *animation_state);
void reset_character_animation_action_state(void *character_state);
int32_t update_character_pair_blend_state(const float position_a[4],
                                          const float position_b[4]);
int32_t is_phase_in_window_centered_at_180(
    int32_t signed_phase, float window_width_degrees);
int32_t select_character_render_action_callback(void *character_state);
int32_t has_adjacent_minus_one_zero_minus_one_descriptor_pattern(
    void *animation_state);
int32_t has_adjacent_one_zero_one_descriptor_pattern(void *animation_state);
int32_t has_positive_one_zero_one_descriptor_pattern(void *animation_state);
int32_t passes_character_render_state_gate(void *character_state);
void update_character_view_projection_coordinates(void *character_state);
void select_character_animation_position_vector(
    void *animation_state, float destination[4]);
void shift_character_animation_pair_along_direction(
    float distance, void *animation_state, const float optional_direction[4]);
void set_character_animation_parent_and_index(
    void *animation_state, void *character_object, int32_t animation_index);
void dispatch_character_animation_event_action(
    void *animation_state, int32_t event_code);
int32_t update_character_animation_motion_state(
    float frame_blend, void *animation_state);
void initialize_character_animation_slot_parameter_state(
    void *character_object, int32_t slot_index);
void update_character_animation_state_mask(void *animation_state,
                                           int32_t requested_mode);
void apply_character_animation_constraint_transform(
    void *character_object, uint32_t selection_mask);
void set_character_animation_transform(void *character_animation_state);
void set_character_animation_state_mode(void *character_state, int8_t mode);
void apply_character_animation_mode_three_adjustment(void *character);
void select_character_animation_sequence(void *animation_state);
void reset_character_animation_playback(void *animation_state);
void reset_character_animation_track_selection(void *animation_state);
void select_character_animation_track(void *animation_state,
                                     uint32_t requested_track,
                                     uint32_t opaque_state_value);
void advance_character_animation_frame_state(
    void *animation_state, int32_t preserve_terminal_state);
void update_character_animation_event_records(
    float animation_time, void *event_records,
    const void *animation_context);
void select_initial_animation_event_id(
    void *event_record_state, const void *animation_context);
void start_character_hyper_control(void *character, int32_t task_option);
void update_character_hyper_control_task(void *task_record);
void record_character_animation_status_event(int32_t selector,
                                             void *character);
void enqueue_character_animation_state_value(
    void *character_state, int32_t requested_value);
int32_t enqueue_character_animation_word_and_report_duplicate(
    void *character_state);
void reset_character_animation_state_queue(void *character_state);
void reset_character_animation_word_queue(void *character_state);
void release_character_animation_rpc_state_if_active(void *character_state);
void configure_character_animation_event(void *object,
                                         int32_t event_mode,
                                         int32_t event_value);
void set_character_animation_rpc_state_to_empty(void *character_state);
void reset_character_animation_record_resources(
    void *character_state, int32_t release_render_resource);
void complete_character_action_mode_transition(void);
void begin_character_animation_event_context_if_idle(
    void *character, uint32_t event_flags);
void *initialize_character_animation_record_pair(void *character_state);
void advance_character_animation_color_blend(void *character_state);

void clear_character_action_state_flags(void *character_state,
                                        uint32_t requested_flags);
void set_character_action_state_flags(void *character_state,
                                      uint32_t requested_flags);
void update_character_timed_flag_state(void *character_state);
void stop_character_timed_flag_state(void *character_state);
void start_character_timed_flag_state(void *character_state);

void set_character_pair_motion_scale_to_one(void *character_state);
int32_t get_character_state_flag_2012(void *character_state);
void round_character_state_value_and_set_flag_2012(void *character_state);

void select_character_animation_variant_state(void *character_state);
void advance_character_animation_variant_state(void *character_state);
void begin_character_animation_transition_status(void *character_state);
void update_character_animation_transition_status(void *character_state);
int32_t update_character_animation_pair_bias(void);
int32_t try_dispatch_character_transition_action(void *character);
int32_t should_apply_character_animation_random_adjustment(void *character);
int32_t test_character_animation_random_threshold(void *character);
int32_t count_matching_character_mask_entries(int32_t key);
void add_character_status_property_value(
    void *character, int32_t selector, int16_t delta);
void *initialize_character_status_property_record(void *character_state);
int16_t get_character_status_property_value(
    void *character, int32_t selector);
void set_character_status_property_value_if_valid(
    void *character, int32_t selector, uint16_t value);
void raise_character_status_property_if_greater(
    void *character, int32_t selector, int16_t candidate);
void cancel_character_animation_transition(void *character_state);

void process_character_animation_mode_0x2a(void *character_state);
void dispatch_character_state_action(void *character_state, int32_t selector);

void advance_character_animation_transition_timer(void *character_state);

void insert_character_state_record_by_unsigned_key(
    void *character_state, const void *record);

int32_t select_character_meta_control_target_index(void *character_state);
void update_character_meta_control_target(void *character_state);
void reset_character_meta_control_state(void *character_state);
void reset_character_animation_event_state(void *character_state,
                                           int32_t retire_pending_task);
void *process_character_animation_mode_record(const void *callback_record);
void select_character_animation_variant_for_meta_index(
    void *character_state, int32_t requested_index);
int32_t lookup_character_animation_transition_rule(
    void *character_state, int32_t requested_index);
int32_t is_character_animation_transition_eligible(void *character_state);
int32_t select_character_animation_variant_group(void *character);
int32_t select_character_animation_variant_group_callback(
    void *unused, void *callback_record);
void process_character_animation_slot_events(void *character,
                                             int32_t slot_index);
void process_character_animation_slot_events_twin(void *character,
                                                  int32_t slot_index);

#endif
