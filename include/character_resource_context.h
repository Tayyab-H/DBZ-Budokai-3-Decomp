#ifndef DBZ3_CHARACTER_RESOURCE_CONTEXT_H
#define DBZ3_CHARACTER_RESOURCE_CONTEXT_H

#include <stddef.h>
#include <stdint.h>

struct CharacterLightTransformOwner;

/* Working layout for the 0x28-byte context passed to character-light setup. */
typedef struct CharacterResourceContext {
    void *resource_a;                                  /* +0x00 */
    void *resource_b;                                  /* +0x04 */
    const void *character_table_entry;                  /* +0x08 */
    int32_t source_row;                                /* +0x0c */
    int32_t source_mode_entry;                          /* +0x10 */
    int32_t unknown_14;                                /* +0x14 */
    int32_t selector_index;                             /* +0x18 */
    struct CharacterLightTransformOwner *owner_out;     /* +0x1c */
    void *selected_resource_view;                       /* +0x20 */
    uint32_t initialization_state;                     /* +0x24 */
} CharacterResourceContext;

typedef char CharacterResourceContext_size_must_be_0x28[
    (sizeof(CharacterResourceContext) == 0x28) ? 1 : -1];
typedef char CharacterResourceContext_owner_must_be_at_0x1c[
    (offsetof(CharacterResourceContext, owner_out) == 0x1c) ? 1 : -1];
typedef char CharacterResourceContext_initialization_state_must_be_at_0x24[
    (offsetof(CharacterResourceContext, initialization_state) == 0x24) ? 1 : -1];

CharacterResourceContext *create_character_resource_context(
    int32_t source_row, int32_t source_mode_entry, int32_t configuration_value,
    int32_t selector_index, int32_t create_light_owner);
void complete_character_resource_context(CharacterResourceContext *context);
int32_t is_character_resource_context_ready(
    const CharacterResourceContext *context);
void release_character_resource_context(CharacterResourceContext *context);

#endif
