#ifndef DBZ3_CHARACTER_COMPONENT_RENDER_H
#define DBZ3_CHARACTER_COMPONENT_RENDER_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterModelDrawRecord {
    uint32_t object_id;          /* +0x00 */
    uint8_t opaque_04[0x0c];
    const void *matrix_context;  /* +0x10 */
    int32_t matrix_index;        /* +0x14 */
    const void *resource_header; /* +0x18 */
    uint32_t relocated_base;     /* +0x1C */
} CharacterModelDrawRecord;

typedef char CharacterModelDrawRecord_size_must_be_0x20[
    (sizeof(CharacterModelDrawRecord) == 0x20) ? 1 : -1];
typedef char CharacterModelDrawRecord_matrix_context_at_0x10[
    (offsetof(CharacterModelDrawRecord, matrix_context) == 0x10) ? 1 : -1];
typedef char CharacterModelDrawRecord_resource_header_at_0x18[
    (offsetof(CharacterModelDrawRecord, resource_header) == 0x18) ? 1 : -1];

/* Draw one optional character component using its stored transform context. */
void draw_character_model_component(const CharacterModelDrawRecord *record);
void draw_character_model_component_with_global_color_override(
    const CharacterModelDrawRecord *record);

/* Walk the packed component-set lists and dispatch their draw helpers. */
void draw_character_component_set(const void *component_set);
void draw_character_component_set_with_cloth_components(
    const void *component_set);

#endif
