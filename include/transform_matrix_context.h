#ifndef DBZ3_TRANSFORM_MATRIX_CONTEXT_H
#define DBZ3_TRANSFORM_MATRIX_CONTEXT_H

#include <stdint.h>

/* Pointer cursors installed by transform-resource and motion-object setup. */
#define DBZ3_TRANSFORM_RESOURCE_SELECTOR_CURSOR \
    (*(uint32_t * volatile *)(uintptr_t)0x004702f0u)
#define DBZ3_TRANSFORM_MATRIX_OUTPUT_CURSOR \
    (*(uint8_t * volatile *)(uintptr_t)0x00470300u)

void build_resource_transform_matrix_hierarchy(const void *root);
void build_motion_object_matrix_hierarchy(const void *root);
void build_view_matrix_from_direction(float destination[16],
                                      const float source_direction[4]);
void apply_display_viewport_to_transform_matrix(void *context,
                                                const float viewport[4]);
void process_transform_matrix_descriptor(const void *descriptor);
void process_transform_matrix_context(void *context, const void *source_matrix,
                                      const uint32_t *transform_descriptor,
                                      int initialize_context);

#endif
