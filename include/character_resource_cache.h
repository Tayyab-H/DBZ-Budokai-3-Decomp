#ifndef DBZ3_CHARACTER_RESOURCE_CACHE_H
#define DBZ3_CHARACTER_RESOURCE_CACHE_H

#include <stddef.h>
#include <stdint.h>

#include "motion_resource_index_state.h"

typedef struct CharacterResourceCacheRecord CharacterResourceCacheRecord;

typedef struct CharacterResourceCacheEntry {
    int32_t file_id;                         /* +0x00; -1 means no file read */
    CharacterResourceCacheRecord *head;      /* +0x04 */
} CharacterResourceCacheEntry;

struct CharacterResourceCacheRecord {
    int16_t motion_name_indices[9];             /* +0x00 */
    uint8_t unknown_12_17[0x06];
    void *descriptor_storage;                /* +0x18 */
    void *motion_object_storage;              /* +0x1c */
    MotionResourceIndexState motion_resource_index_state; /* +0x20 */
    CharacterResourceCacheEntry *cache_entry; /* +0x80 */
    void *relocated_resource_payload;           /* +0x84 */
    void *resource_entry_0;                     /* +0x88 */
    void *resource_entry_1;                     /* +0x8c */
    void *file_request;                       /* +0x90 */
    void *request_status_view;                  /* +0x94; aliases file_request */
    uint32_t initialization_state;              /* +0x98 */
    int32_t selector_key;                     /* +0x9c */
    uint32_t reference_count;                 /* +0xa0 */
    CharacterResourceCacheRecord *previous;   /* +0xa4 */
    CharacterResourceCacheRecord *next;       /* +0xa8 */
    uint32_t unknown_ac;
};

typedef char CharacterResourceCacheEntry_size_must_be_8[
    (sizeof(CharacterResourceCacheEntry) == 8) ? 1 : -1];
typedef char CharacterResourceCacheRecord_size_must_be_b0[
    (sizeof(CharacterResourceCacheRecord) == 0xb0) ? 1 : -1];
typedef char CharacterResourceCacheRecord_selector_must_be_at_9c[
    (offsetof(CharacterResourceCacheRecord, selector_key) == 0x9c) ? 1 : -1];
typedef char CharacterResourceCacheRecord_next_must_be_at_a8[
    (offsetof(CharacterResourceCacheRecord, next) == 0xa8) ? 1 : -1];
typedef char CharacterResourceCacheRecord_unknown_12_must_be_at_12[
    (offsetof(CharacterResourceCacheRecord, unknown_12_17) == 0x12) ? 1 : -1];
typedef char CharacterResourceCacheRecord_resource_index_state_must_be_at_20[
    (offsetof(CharacterResourceCacheRecord, motion_resource_index_state) == 0x20) ? 1 : -1];

void set_character_resource_pool_mode_flags(uint32_t first_pool,
                                             uint32_t value);
void set_character_resource_file_mode(uint32_t mode);
void *allocate_character_resource_block(uint32_t pool_index,
                                        uint32_t byte_count);
void *queue_character_resource_file(uint32_t pool_index, uint32_t file_id,
                                    void *destination, int work_option);
CharacterResourceCacheRecord *get_or_allocate_character_resource(
    int32_t source_row, int32_t source_mode_entry,
    int32_t configuration_value, int32_t selector_key);
void complete_character_resource_load(CharacterResourceCacheRecord *record);
int32_t is_character_resource_load_ready(
    const CharacterResourceCacheRecord *record);
void release_character_resource_cache(CharacterResourceCacheRecord *record);
MotionResourceIndexState *initialize_motion_resource_index_state(
                                             MotionResourceIndexState *state,
                                             const void *motion_object,
                                             int32_t group_index);
void update_motion_track_sample_history(
    CharacterResourceCacheRecord *record, int8_t requested_selector,
    uint8_t sample_value);

#endif
