#ifndef DBZ3_CHARACTER_RENDER_COMPONENT_REQUESTS_H
#define DBZ3_CHARACTER_RENDER_COMPONENT_REQUESTS_H

#include <stddef.h>
#include <stdint.h>

/* Eight 0x1c-byte records beginning at character state +0x1df8. The
 * resource-view fields and the request/ready words are visible in the
 * 0x001C8500 and 0x001C89A0 access sequences. */
typedef struct CharacterRenderComponentRequestSlot {
    void *payload;                         /* +0x00 */
    void *resource_views[4];               /* +0x04 .. +0x13 */
    void *request;                         /* +0x14 */
    uint32_t ready;                        /* +0x18 */
} CharacterRenderComponentRequestSlot;

typedef char CharacterRenderComponentRequestSlot_size_must_be_0x1c[
    (sizeof(CharacterRenderComponentRequestSlot) == 0x1c) ? 1 : -1];
typedef char CharacterRenderComponentRequestSlot_request_must_be_at_0x14[
    (offsetof(CharacterRenderComponentRequestSlot, request) == 0x14)
        ? 1 : -1];
typedef char CharacterRenderComponentRequestSlot_ready_must_be_at_0x18[
    (offsetof(CharacterRenderComponentRequestSlot, ready) == 0x18)
        ? 1 : -1];

/* Twenty-byte per-slot setup record at character state +0x1d14. Only the
 * fields written by 0x001C8A50 are named; the table pointer is selected from
 * a signed halfword in g_animation_variant_definition_data. */
typedef struct CharacterRenderSlotMetadata {
    uint16_t unknown_00;
    int16_t selected_meta_index;            /* +0x02 */
    int16_t configuration_value;            /* +0x04 */
    uint8_t setup_state;                    /* +0x06 */
    uint8_t unknown_07;
    uint32_t unknown_08;
    uint32_t unknown_0c;
    void *selected_resource_view;           /* +0x10 */
} CharacterRenderSlotMetadata;

typedef char CharacterRenderSlotMetadata_size_must_be_0x14[
    (sizeof(CharacterRenderSlotMetadata) == 0x14) ? 1 : -1];
typedef char CharacterRenderSlotMetadata_view_must_be_at_0x10[
    (offsetof(CharacterRenderSlotMetadata, selected_resource_view) == 0x10)
        ? 1 : -1];

/* A 0x50-byte per-character variant record used by 0x001C8B50. Only the
 * signed slot selectors at +0x14 and +0x16 are established by target reads. */
typedef struct CharacterRenderVariantSelectionRecord {
    uint8_t unknown_00[0x14];
    int16_t slot_selector_14;                /* +0x14 */
    int16_t slot_selector_16;                /* +0x16 */
    uint8_t unknown_18[0x38];
} CharacterRenderVariantSelectionRecord;

typedef char CharacterRenderVariantSelectionRecord_size_must_be_0x50[
    (sizeof(CharacterRenderVariantSelectionRecord) == 0x50) ? 1 : -1];
typedef char CharacterRenderVariantSelectionRecord_selector_14_must_be_at_14[
    (offsetof(CharacterRenderVariantSelectionRecord, slot_selector_14) == 0x14)
        ? 1 : -1];
typedef char CharacterRenderVariantSelectionRecord_selector_16_must_be_at_16[
    (offsetof(CharacterRenderVariantSelectionRecord, slot_selector_16) == 0x16)
        ? 1 : -1];

/* Pointer table at ELF address 0x00428ab0, used by the slot setup path. */
extern void *const g_character_render_resource_view_table[];

void update_character_slot_component_request(void *character_state,
                                             int32_t slot_index);
void release_character_slot_component_request(void *character_state,
                                              int32_t slot_index);
void release_character_render_component_requests(void *character_state);
void release_active_character_render_component_requests(void);
void initialize_character_render_records(void);
void initialize_character_render_record_state(void *character_record,
                                              int32_t unused_argument);
void teardown_character_render_records_and_reinitialize(void);
void teardown_character_render_records(void);
void *queue_character_render_slot_component_file_request_if_idle(
    void *character_state, int32_t slot_index);
void *request_character_render_slot_resource(void *character_state,
                                             int32_t slot_index);
void *create_character_render_slot_resource_context(
    void *character_state, int32_t slot_index, int32_t selected_meta_index,
    int32_t configuration_value, int32_t source_row);
void refresh_character_slot_resource_state(void *character_state,
                                           int32_t slot_index);
void release_unselected_character_slot_requests(
    void *character_state, int32_t preserve_index);
void release_unselected_character_render_contexts(
    void *character_state, int32_t preserve_index);
void release_character_render_slot(void *character_state,
                                   int32_t slot_index);
void release_character_render_context_and_components(
    void *character_state, int32_t preserve_index);
void *request_character_render_variant_resources(
    void *character_state,
    const CharacterRenderVariantSelectionRecord *selection_record);

#endif
