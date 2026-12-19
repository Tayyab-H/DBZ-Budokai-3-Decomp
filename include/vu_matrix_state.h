#ifndef DBZB3_VU_MATRIX_STATE_H
#define DBZB3_VU_MATRIX_STATE_H

#include <stdint.h>

#ifndef DBZ3_ADDR_VU_RENDER_STATE_CONTEXT
#define DBZ3_ADDR_VU_RENDER_STATE_CONTEXT 0x003f0800u
#endif
#ifndef DBZ3_ADDR_VU_MATRIX_ROTATION_SCRATCH
#define DBZ3_ADDR_VU_MATRIX_ROTATION_SCRATCH 0x0047e000u
#endif

/* The VU matrix occupies vf28-vf31; these helpers preserve its hidden ABI. */
void save_vu_matrix_and_load_optional(const void *source);
void restore_vu_matrix_from_saved_context(void);
int32_t push_vu_register_state(const void *replacement_context);
int32_t pop_vu_register_states(uint32_t count);
void discard_vu_matrix_states(uint32_t count);
void copy_vu_matrix_stack_top_or_load(void *destination);
void invert_affine_matrix_or_current_vu_transform(float matrix[16]);
void transform_vectors_with_vu_matrix(const float input_vectors[4][4]);
void add_xyz_vector_to_adjacent_pair(float destination[2][4],
                                    const float addend[4]);
void compose_matrix_into_vu_matrix(const float matrix[4][4]);
void compose_transform_vector_in_vu_matrix(const void *transform_vector);
void compose_vu_translation_from_three_axes(float first, float second,
                                             float third);
void set_vu_matrix_translation_xyz(float x, float y, float z);
void scale_active_vu_matrix_xyz_from_scalars(float scale_x, float scale_y,
                                             float scale_z);
void swap_loaded_vu_matrix_with_active_registers(void);
void transform_one_vector_with_vu_matrix(const float input[4],
                                         float output[4]);
void transform_direction_xyz_with_vu_matrix(const float input[4],
                                            float output[4]);
void scale_active_vu_matrix_xyz(const float scale[4]);
void store_current_vu_translation(float destination[4]);
void load_motion_translation_into_vu(const float source[4]);
void store_motion_matrix_from_vu(void *destination);

#endif
