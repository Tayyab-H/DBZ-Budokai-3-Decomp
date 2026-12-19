#ifndef DBZ3_CHARACTER_LIGHT_TRANSFORM_H
#define DBZ3_CHARACTER_LIGHT_TRANSFORM_H

#include "transform_record_pool.h"
#include "character_resource_context.h"

#include <stddef.h>
#include <stdint.h>

typedef struct CharacterLightTransformOwner {
    TransformRecord50 *transform_record; /* +0x00 */
    int32_t source_slot;                 /* +0x04 */
    uint32_t selector_mask;              /* +0x08 */
    uint32_t mode0_enabled;                /* +0x0c; gates update callback 0 */
    const float *mode1_point_a;            /* +0x10; update callback 1 */
    const float *mode1_point_b;            /* +0x14; update callback 1 */
    const float (**source_vector_pair_handle)[4]; /* +0x18; update modes 2-4 */
    float mode4_angle_parameter;           /* +0x1c; update callback 4 */
    uint32_t unknown_20_37[6];
} CharacterLightTransformOwner;

typedef CharacterResourceContext CharacterLightSourceContext;

typedef char CharacterLightTransformOwner_size_must_be_0x38[
    (sizeof(CharacterLightTransformOwner) == 0x38) ? 1 : -1];
typedef char CharacterLightTransformOwner_mode1_points_must_start_at_0x10[
    (offsetof(CharacterLightTransformOwner, mode1_point_a) == 0x10) ? 1 : -1];
typedef char CharacterLightTransformOwner_vector_pair_must_be_at_0x18[
    (offsetof(CharacterLightTransformOwner, source_vector_pair_handle) == 0x18)
        ? 1 : -1];
typedef char CharacterLightSourceContext_owner_must_be_at_0x1c[
    (offsetof(CharacterLightSourceContext, owner_out) == 0x1c) ? 1 : -1];

CharacterLightTransformOwner *allocate_character_light_transform_owner(void);
CharacterLightTransformOwner *initialize_character_light_transform(
    CharacterLightSourceContext *source);
void release_character_light_transform_owner(
    CharacterLightTransformOwner *owner);

#endif
