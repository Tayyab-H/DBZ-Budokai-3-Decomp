#ifndef DBZ3_CHARACTER_CLOTH_COMPONENT_H
#define DBZ3_CHARACTER_CLOTH_COMPONENT_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterClothGridSample {
    float collision_center[4];  /* +0x00, transformed into grid space */
    uint8_t opaque_10[0x20];
    float collision_radius;       /* +0x30 */
    float collision_radius_squared; /* +0x34 */
    int32_t matrix_index;         /* +0x38 */
    uint32_t opaque_3c;
} CharacterClothGridSample;

typedef struct CharacterClothTransformSlot {
    int32_t mapped_matrix_index;
    void *output_vertex;
} CharacterClothTransformSlot;

typedef struct CharacterClothRenderResourceContext {
    const void *resource_header;
    uint32_t relocated_base;
} CharacterClothRenderResourceContext;

typedef char CharacterClothGridSample_size_must_be_0x40[
    (sizeof(CharacterClothGridSample) == 0x40) ? 1 : -1];
typedef char CharacterClothGridSample_matrix_index_must_be_at_0x38[
    (offsetof(CharacterClothGridSample, matrix_index) == 0x38) ? 1 : -1];
typedef char CharacterClothGridSample_radius_must_be_at_0x30[
    (offsetof(CharacterClothGridSample, collision_radius) == 0x30) ? 1 : -1];
typedef char CharacterClothGridSample_radius_squared_must_be_at_0x34[
    (offsetof(CharacterClothGridSample, collision_radius_squared) == 0x34) ? 1 : -1];

typedef struct CharacterClothComponent {
    void *cloth_grid;
    CharacterClothGridSample *sample_storage;
    CharacterClothTransformSlot transform_slots[8]; /* +0x08, stride 8 */
    int32_t source_height;             /* +0x48, transform-slot count */
    int32_t palette_matrix_index;      /* +0x4C */
    uint32_t opaque_50;
    int32_t output_matrix_index_a;     /* +0x54 */
    const float *output_vector_a;      /* +0x58 */
    int32_t output_matrix_index_b;     /* +0x5C */
    const float *output_vector_b;      /* +0x60 */
    int32_t source_width;              /* +0x64, sample count */
    const uint8_t *source_record;      /* +0x68 */
    void *runtime_context;             /* +0x6C, populated by the caller */
    CharacterClothRenderResourceContext *render_resource_context; /* +0x70 */
    uint8_t opaque_74[0x0c];
} CharacterClothComponent;

typedef char MWCC_layout_check_1[(sizeof(CharacterClothComponent) == 0x80) ? 1 : -1];
typedef char MWCC_layout_check_2[(offsetof(CharacterClothComponent, transform_slots) == 0x08) ? 1 : -1];
typedef char MWCC_layout_check_3[(offsetof(CharacterClothComponent, source_height) == 0x48) ? 1 : -1];
typedef char MWCC_layout_check_4[(offsetof(CharacterClothComponent, palette_matrix_index) == 0x4c) ? 1 : -1];
typedef char MWCC_layout_check_5[(offsetof(CharacterClothComponent, output_matrix_index_a) == 0x54) ? 1 : -1];
typedef char MWCC_layout_check_6[(offsetof(CharacterClothComponent, source_width) == 0x64) ? 1 : -1];
typedef char MWCC_layout_check_7[(offsetof(CharacterClothComponent, source_record) == 0x68) ? 1 : -1];
typedef char MWCC_layout_check_8[(offsetof(CharacterClothComponent, runtime_context) == 0x6c) ? 1 : -1];
typedef char MWCC_layout_check_9[(sizeof(CharacterClothTransformSlot) == 8) ? 1 : -1];
typedef char MWCC_layout_check_10[(offsetof(CharacterClothComponent, render_resource_context) == 0x70) ? 1 : -1];
typedef char MWCC_layout_check_11[(sizeof(CharacterClothRenderResourceContext) == 8) ? 1 : -1];

uint32_t character_cloth_grid_storage_size(int32_t height, int32_t layers,
                                           int32_t width);
CharacterClothComponent *create_character_cloth_component(
    const void *source_record);
void update_character_cloth_component(CharacterClothComponent *component);
void draw_character_cloth_component(CharacterClothComponent *component);
void initialize_character_cloth_component_runtime(
    CharacterClothComponent *component,
    void *motion_object,
    void *opaque_context);

#endif
