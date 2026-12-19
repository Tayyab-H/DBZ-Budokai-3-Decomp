#ifndef DBZ3_CHARACTER_MODEL_RESOURCE_H
#define DBZ3_CHARACTER_MODEL_RESOURCE_H

#include <stddef.h>
#include <stdint.h>

#include "character_auxiliary_resources.h"
#include "motion_object.h"

typedef struct CharacterModelResourceEntry {
    int32_t file_id;
    uint32_t auxiliary_id;
    void *resource_head;
} CharacterModelResourceEntry;

typedef struct CharacterModelResourceRuntime {
    int16_t initial_motion_value;           /* +0x00; copied from motion +0x40C; meaning open */
    int16_t motion_name_indices[21];         /* +0x02 */
    uint32_t opaque_2c;
    int16_t secondary_motion_name_indices[9]; /* +0x30 */
    uint8_t opaque_42[0x06];
} CharacterModelResourceRuntime;

typedef struct CharacterMotionMatrixBinding {
    int16_t matrix_indices[9];       /* +0x00 */
    uint8_t opaque_12[0x0a];
    MotionObject *motion_object;     /* +0x1C */
} CharacterMotionMatrixBinding;

typedef struct CharacterModelResource {
    CharacterModelResourceRuntime runtime;   /* +0x00 */
    void *descriptor_storage;       /* +0x48 */
    void *motion_object_storage;    /* +0x4C */
    int32_t resource_kind;          /* +0x50, sign-extended from a table halfword */
    CharacterModelResourceEntry *entry; /* +0x54 */
    CharacterAuxiliaryResourceSet *auxiliary_resource; /* +0x58 */
    void *resource_entry_1;         /* +0x5C */
    uint32_t cache_key;             /* +0x60 */
    void *relocated_resource_payload; /* +0x64 */
    void *resource_entry_0;         /* +0x68 */
    void *request_or_work_reference; /* +0x6C */
    void *request_status_view;      /* +0x70; cleared after setup */
    uint32_t initialization_state;  /* +0x74 */
    int32_t selector;               /* +0x78 */
    uint32_t reference_count;       /* +0x7C */
    struct CharacterModelResource *previous; /* +0x80 */
    struct CharacterModelResource *next;     /* +0x84 */
    uint8_t opaque_88[0x08];
} CharacterModelResource;

typedef char MWCC_layout_check_1[(sizeof(CharacterModelResourceEntry) == 0x0c) ? 1 : -1];
typedef char MWCC_layout_check_2[(offsetof(CharacterModelResourceEntry, resource_head) == 0x08) ? 1 : -1];
typedef char MWCC_layout_check_3[(sizeof(CharacterModelResourceRuntime) == 0x48) ? 1 : -1];
typedef char MWCC_layout_check_16[(offsetof(CharacterModelResourceRuntime, initial_motion_value) == 0x00) ? 1 : -1];
typedef char MWCC_layout_check_17[(offsetof(CharacterModelResourceRuntime, motion_name_indices) == 0x02) ? 1 : -1];
typedef char MWCC_layout_check_21[(offsetof(CharacterModelResourceRuntime, secondary_motion_name_indices) == 0x30) ? 1 : -1];
typedef char MWCC_layout_check_18[(sizeof(CharacterModelResource) == 0x90) ? 1 : -1];
typedef char CharacterMotionMatrixBinding_size_must_be_0x20[
    (sizeof(CharacterMotionMatrixBinding) == 0x20) ? 1 : -1];
typedef char CharacterMotionMatrixBinding_motion_object_must_be_at_0x1c[
    (offsetof(CharacterMotionMatrixBinding, motion_object) == 0x1c) ? 1 : -1];
typedef char MWCC_layout_check_4[(offsetof(CharacterModelResource, descriptor_storage) == 0x48) ? 1 : -1];
typedef char MWCC_layout_check_5[(offsetof(CharacterModelResource, motion_object_storage) == 0x4c) ? 1 : -1];
typedef char MWCC_layout_check_6[(offsetof(CharacterModelResource, resource_kind) == 0x50) ? 1 : -1];
typedef char MWCC_layout_check_7[(offsetof(CharacterModelResource, entry) == 0x54) ? 1 : -1];
typedef char MWCC_layout_check_8[(offsetof(CharacterModelResource, auxiliary_resource) == 0x58) ? 1 : -1];
typedef char MWCC_layout_check_9[(offsetof(CharacterModelResource, cache_key) == 0x60) ? 1 : -1];
typedef char MWCC_layout_check_10[(offsetof(CharacterModelResource, request_or_work_reference) == 0x6c) ? 1 : -1];
typedef char MWCC_layout_check_11[(offsetof(CharacterModelResource, request_status_view) == 0x70) ? 1 : -1];
typedef char MWCC_layout_check_12[(offsetof(CharacterModelResource, selector) == 0x78) ? 1 : -1];
typedef char MWCC_layout_check_13[(offsetof(CharacterModelResource, reference_count) == 0x7c) ? 1 : -1];
typedef char MWCC_layout_check_14[(offsetof(CharacterModelResource, previous) == 0x80) ? 1 : -1];
typedef char MWCC_layout_check_15[(offsetof(CharacterModelResource, next) == 0x84) ? 1 : -1];
typedef char MWCC_layout_check_19[(offsetof(CharacterModelResource, initialization_state) == 0x74) ? 1 : -1];
typedef char MWCC_layout_check_20[(offsetof(CharacterModelResource, resource_entry_0) == 0x68) ? 1 : -1];
typedef char MWCC_layout_check_22[(offsetof(CharacterModelResource, resource_entry_1) == 0x5c) ? 1 : -1];
typedef char MWCC_layout_check_23[(offsetof(CharacterModelResource, relocated_resource_payload) == 0x64) ? 1 : -1];

CharacterModelResource *get_or_allocate_character_model_resource(
    int32_t source_row, int32_t source_mode_entry,
    int32_t configuration_value, int32_t selector);
void initialize_character_model_resource(CharacterModelResource *resource);
void transfer_character_model_motion_matrices(
    const CharacterMotionMatrixBinding *binding,
    const CharacterModelResource *model_resource,
    int32_t model_to_binding);
void map_character_model_secondary_motion_names(
    int16_t *destination_indices, const void *motion_object);
int32_t is_character_model_resource_ready(
    const CharacterModelResource *resource);
void release_character_model_resource(CharacterModelResource *resource);

#endif
