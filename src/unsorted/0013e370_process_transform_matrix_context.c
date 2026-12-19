#include <stdint.h>
#include "transform_matrix_context.h"
#include "vu_matrix_state.h"

extern void FUN_00140420(const void *, const uint32_t **, const uint32_t **, uint32_t *);
extern void FUN_00140010(const void *, const uint32_t **, uint32_t *);

void process_transform_matrix_context(void *context, const void *source_matrix, const uint32_t *transform_descriptor, int initialize_context)
{
  uint8_t *bytes = (uint8_t *) context;
  uint32_t *output;
  void *matrix;
  const uint32_t *descriptor_cursor;
  const uint32_t *record_cursor;
  push_vu_register_state(0);
  matrix = bytes + 0x40;
  output = (uint32_t *) (bytes + 0x80);
  if (initialize_context == 0)
  {
    build_view_matrix_from_direction((float *) matrix, (const float *) source_matrix);
    ((float *) output)[0] = 100000.0f;
    ((float *) output)[1] = 100000.0f;
    ((float *) output)[2] = -100000.0f;
    ((float *) output)[3] = -100000.0f;
  }
  compose_matrix_into_vu_matrix((const float (*)[4]) matrix);
  descriptor_cursor = transform_descriptor + 2;
  if (((const volatile uint32_t *) transform_descriptor)[0])
  {
    const uint32_t *linked_node = (const uint32_t *) ((uintptr_t) ((const volatile uint32_t *) transform_descriptor)[0]);
    const uint32_t *resource_context = (const uint32_t *) ((uintptr_t) linked_node[0]);
    const void *resource = (const void *) ((uintptr_t) ((const volatile uint32_t *) resource_context)[5]);
    record_cursor = (const uint32_t *) (((const uint8_t *) ((uintptr_t) ((const volatile uint32_t *) transform_descriptor)[0])) + 8);
    FUN_00140420(resource, &record_cursor, &descriptor_cursor, output);
  }
  else
  {
    const uint32_t *resource_record = (const uint32_t *) ((uintptr_t) transform_descriptor[1]);
    FUN_00140010((const void *) ((uintptr_t) resource_record[5]), &descriptor_cursor, output);
  }
  apply_display_viewport_to_transform_matrix(context, (const float *) output);
  pop_vu_register_states(1);
}

