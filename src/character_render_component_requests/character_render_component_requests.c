#include <stdint.h>

#include "character_animation_state.h"
#include "character_resource_component_binding.h"
#include "character_render_component_requests.h"
#include "character_render_resource_refresh.h"
#include "character_resource_context.h"
#include "render_data_context.h"

extern void FUN_0012c360(void *address);
extern void *FUN_001a50f0(void *resource, int32_t index);
extern void *queue_file_read_by_id(uint32_t file_id, void *destination,
                                   int work_option);
extern void release_file_request(void *request, int release_option);
extern void release_file_work_reference(void *work_reference);
extern void FUN_001ca8f0(void *resource_context);
extern void reset_character_shot_control_runtime(void);
extern void reset_character_animation_record_resources(
    void *character_state, int32_t reset_resources);
extern void retire_tcb_records_by_masks(uint32_t match_mask,
                                       uint32_t match_value,
                                       int32_t retire_active);

/* Target 0x001C8860. Resolve the slot's context when absent, then queue its
 * pending file read. A new request takes precedence over the context view. */
void *request_character_render_slot_resource(void *character_state,
                                             int32_t slot_index);


/* Target 0x001C89A0. Queue one slot's selected component file when the slot
 * has neither a completed payload nor an outstanding request. */
void *queue_character_render_slot_component_file_request_if_idle(
    void *character_state, int32_t slot_index);


/* Target 0x001C8A50. Initialize a slot's metadata and resource context from
 * the selected variant, then publish its context and selected view. */
void *create_character_render_slot_resource_context(
    void *character_state, int32_t slot_index, int32_t selected_meta_index,
    int32_t configuration_value, int32_t source_row);


/* Target 0x001C8500. Turn one queued slot-component request into its work
 * payload and four looked-up resource addresses. */
void update_character_slot_component_request(void *character_state,
                                             int32_t slot_index);


/* Target 0x001C82C0. Release one slot's pending file request or its completed
 * work reference, then clear the corresponding slot-component fields. */
void release_character_slot_component_request(void *character_state,
                                              int32_t slot_index);


/* Target 0x001C8340. Release both shared component requests and all eight
 * character render-slot contexts, including their per-slot file records. */
void release_character_render_component_requests(void *character_state);


/* Target 0x001C8E60. Release each active character's render-component
 * requests using the shared render-record stride. */
void release_active_character_render_component_requests(void);


/* Target 0x001C8EE0. Tear down each active record's render requests, reset
 * its animation resources, retire the transition tasks, then rebuild the
 * character render records. */
void teardown_character_render_records_and_reinitialize(void);


/* Target 0x001C8FE0. Tear down each active record's render requests, reset
 * its animation resources, and retire the transition tasks. */
void teardown_character_render_records(void);


/* Target 0x001C8480. Refresh one slot's component request and, when its
 * render context is not yet initialized, set up animation and resource state. */
void refresh_character_slot_resource_state(void *character_state,
                                           int32_t slot_index)
{
    uint8_t *state = (uint8_t *)character_state;
    volatile uint32_t *slot_word;
    CharacterResourceContext *slot_context;

    update_character_slot_component_request(character_state, slot_index);
    slot_word = (volatile uint32_t *)(void *)(state + 0x1db8u) + slot_index;
    slot_context = (CharacterResourceContext *)(uintptr_t)*slot_word;
    if (slot_context != 0 && slot_context->initialization_state == 0) {
        FUN_001ca8f0(slot_context);
        initialize_character_animation_slot_parameter_state(
            character_state, slot_index);
        update_character_resource_component_bindings(
            character_state, slot_index, 0);
    }
}

/* Target 0x001C8050. Release pending component requests for slots 1-7 while
 * preserving the three selected indices and the caller-specified index. */
void release_unselected_character_slot_requests(
    void *character_state, int32_t preserve_index);


/* Target 0x001C80E0. Release non-selected render contexts, refreshing either
 * embedded animation binding first when it points at a context being freed. */
void release_unselected_character_render_contexts(
    void *character_state, int32_t preserve_index);


/* Target 0x001C8210. Release one render context and its component request
 * record, preserving animation bindings that still reference that context. */
void release_character_render_slot(void *character_state,
                                   int32_t slot_index);


/* Target 0x001C81D0. Apply the context sweep and request sweep in target
 * order, preserving the caller's selected index in both passes. */
void release_character_render_context_and_components(
    void *character_state, int32_t preserve_index)
{
    release_unselected_character_render_contexts(character_state,
                                                 preserve_index);
    release_unselected_character_slot_requests(character_state,
                                               preserve_index);
}
