#ifndef DBZ3_CHARACTER_AUXILIARY_RESOURCES_H
#define DBZ3_CHARACTER_AUXILIARY_RESOURCES_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterAuxiliaryResourceSet {
    void *component_buffers[8];       /* +0x00 */
    void *file_resources[2];          /* +0x20 */
    void *cloth_component;            /* +0x28 */
    int8_t component_buffer_count;     /* +0x2C */
    int8_t file_resource_count;       /* +0x2D */
    int8_t cloth_component_count;     /* +0x2E */
    uint8_t opaque_2f;
    void *motion_object;              /* +0x30, set during runtime setup */
    void *opaque_context;             /* +0x34, set during runtime setup */
    const void *source_table;          /* +0x38 */
    void *resource_data_3c;            /* +0x3C, cleared after setup */
    uint8_t flag_40;
    uint8_t flag_41;
    uint8_t opaque_42[2];
} CharacterAuxiliaryResourceSet;

typedef char MWCC_layout_check_1[(sizeof(CharacterAuxiliaryResourceSet) == 0x44) ? 1 : -1];
typedef char MWCC_layout_check_2[(offsetof(CharacterAuxiliaryResourceSet, resource_data_3c) == 0x3c) ? 1 : -1];
typedef char MWCC_layout_check_3[(offsetof(CharacterAuxiliaryResourceSet, component_buffer_count) == 0x2c) ? 1 : -1];
typedef char MWCC_layout_check_4[(offsetof(CharacterAuxiliaryResourceSet, motion_object) == 0x30) ? 1 : -1];
typedef char MWCC_layout_check_5[(offsetof(CharacterAuxiliaryResourceSet, source_table) == 0x38) ? 1 : -1];
typedef char MWCC_layout_check_6[(offsetof(CharacterAuxiliaryResourceSet, flag_41) == 0x41) ? 1 : -1];

CharacterAuxiliaryResourceSet *load_character_auxiliary_resource_set(
    const void *source_table);
void initialize_character_auxiliary_resource_set(
    CharacterAuxiliaryResourceSet *set,
    void *motion_object,
    void *opaque_context);
void mark_character_auxiliary_resources_active(
    CharacterAuxiliaryResourceSet *set);
int32_t character_resource_buffer_is_ready(const void *buffer);
int32_t character_cloth_component_is_ready(const void *component);
int32_t are_character_auxiliary_resources_ready(
    const CharacterAuxiliaryResourceSet *set);

#endif
