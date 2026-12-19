#ifndef DBZ3_CHARACTER_COMPONENT_STATE_H
#define DBZ3_CHARACTER_COMPONENT_STATE_H

#include <stdint.h>

#include "transform_matrix_context.h"

int32_t install_character_transform_resource_context(
    const void *transform_object);
void prepare_resource_transform_matrix(const void *transform_object);
int32_t process_resource_transform_object(const void *transform_object);
void prepare_character_component_render_state(
    const void *character_record, const void *optional_context);

#endif
