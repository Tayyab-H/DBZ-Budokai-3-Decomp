#ifndef DBZ3_CHARACTER_CLOTH_RENDER_H
#define DBZ3_CHARACTER_CLOTH_RENDER_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterClothRenderData {
    uint8_t opaque_00[0x54];
    const uint8_t *vertex_records; /* +0x54, each record is 0x80 bytes */
    uint8_t opaque_58[0x08];
    uint32_t opaque_render_parameter_60; /* +0x60, selected by draw pass */
    int32_t opaque_render_parameter_64; /* +0x64; negative suppresses pass 2 */
    int16_t vertex_columns;        /* +0x6C */
    int16_t vertex_rows;           /* +0x6E */
} CharacterClothRenderData;

/* Opt-in because MWCC 2.4 rejects sizeof/offsetof in typedef array bounds. */
#if defined(DBZ3_ENABLE_LAYOUT_ASSERTS)
typedef char CharacterClothRenderData_size_must_be_0x70[
    (sizeof(CharacterClothRenderData) == 0x70) ? 1 : -1];
typedef char CharacterClothRenderData_vertices_must_be_at_0x54[
    (offsetof(CharacterClothRenderData, vertex_records) == 0x54) ? 1 : -1];
typedef char CharacterClothRenderData_parameter_60_must_be_at_0x60[
    (offsetof(CharacterClothRenderData, opaque_render_parameter_60) == 0x60) ? 1 : -1];
typedef char CharacterClothRenderData_pass_control_64_must_be_at_0x64[
    (offsetof(CharacterClothRenderData, opaque_render_parameter_64) == 0x64) ? 1 : -1];
typedef char CharacterClothRenderData_columns_must_be_at_0x6c[
    (offsetof(CharacterClothRenderData, vertex_columns) == 0x6c) ? 1 : -1];
typedef char CharacterClothRenderData_rows_must_be_at_0x6e[
    (offsetof(CharacterClothRenderData, vertex_rows) == 0x6e) ? 1 : -1];
#endif

/* Draw one two-row triangle strip for each adjacent pair of grid rows. */
void draw_character_cloth_grid(const CharacterClothRenderData *cloth);

/* Target 0x001D16F0. Emits configured passes over adjacent grid rows. */
void draw_character_cloth_grid_configured_surface(
    const CharacterClothRenderData *cloth);

/* The caller passes a pointer slot; a null slot is ignored. */
void draw_character_cloth_grid_from_slot(
    const CharacterClothRenderData *const *cloth_slot);

#endif
