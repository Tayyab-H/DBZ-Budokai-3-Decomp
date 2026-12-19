#ifndef DBZ3_VU_MATRIX_ROTATION_H
#define DBZ3_VU_MATRIX_ROTATION_H

#include <stdint.h>

/* Rotate the current vf29/vf30 basis pair in the YZ plane by radians. */
void rotate_vu_matrix_yz_basis(float radians);
void rotate_vu_matrix_xz_basis(float radians);
/* Rotate all four loaded matrix vectors around Y by a 16-bit turn phase. */
void rotate_loaded_vu_matrix_about_y(uint32_t phase);
/* Rotate all four loaded matrix vectors around Z by radians. */
void rotate_loaded_vu_matrix_about_z(float radians);
/* Target 0x0013B620 rotates only vf28/vf30 using an unsigned turn phase. */
void rotate_loaded_vu_matrix_pair_about_y(uint32_t phase);
/* Target 0x0013B6B0 rotates the vf28/vf29 basis pair about Z by radians. */
void rotate_loaded_vu_matrix_pair_about_z(float radians);

#endif
