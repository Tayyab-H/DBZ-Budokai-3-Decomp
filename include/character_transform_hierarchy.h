#ifndef DBZ3_CHARACTER_TRANSFORM_HIERARCHY_H
#define DBZ3_CHARACTER_TRANSFORM_HIERARCHY_H

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterTransformNode {
    float rotation[4];                 /* +0x00, quaternion passed to VU helper */
    float translation[4];              /* +0x10, transformed into vf31 */
    uint8_t opaque_20[0x20];
    struct CharacterTransformNode *child; /* +0x40 */
    uint32_t opaque_44;
    int16_t transform_slot;            /* +0x48, signed table index */
    uint8_t opaque_4a[6];
} CharacterTransformNode;

typedef char CharacterTransformNode_size_must_be_0x50[
    (sizeof(CharacterTransformNode) == 0x50) ? 1 : -1];
typedef char CharacterTransformNode_translation_offset_must_be_0x10[
    (offsetof(CharacterTransformNode, translation) == 0x10) ? 1 : -1];
typedef char CharacterTransformNode_child_offset_must_be_0x40[
    (offsetof(CharacterTransformNode, child) == 0x40) ? 1 : -1];
typedef char CharacterTransformNode_slot_offset_must_be_0x48[
    (offsetof(CharacterTransformNode, transform_slot) == 0x48) ? 1 : -1];

/* The selection words are addressed from byte offset +8 in this context. */
void apply_character_transform_hierarchy(void *selection_context,
                                         CharacterTransformNode *node);

/* Target 0x0029D080; applies node quaternions from the deepest child upward. */
void apply_character_quaternion_transform_hierarchy(CharacterTransformNode *node);

/* Target 0x0029D310; optionally starts from identity and saves the result. */
void evaluate_character_quaternion_hierarchy(
    CharacterTransformNode *node,
    float output_matrix[16]);

#endif
