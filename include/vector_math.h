#ifndef DBZB3_VECTOR_MATH_H
#define DBZB3_VECTOR_MATH_H

float distance_between_xyz_points(const float left[4], const float right[4]);
float squared_distance_between_xyz_points(const float left[4],
                                         const float right[4]);
float length_xyz(const float vector[4]);
float squared_length_xyz(const float vector[4]);
float normalize_vector3_in_place(float vector[4]);
void scale_vector4(float scalar, float destination[4], const float source[4]);
float normalize_xyz_copy_and_return_length(float destination[4],
                                          const float source[4]);
float scale_normalize_xyz_copy_and_return_length(
    float scale, float destination[4], const float source[4]);
float dot_product_xyz(const float left[4], const float right[4]);
void vu_subtract_xyz(float output[4], const float left[4], const float right[4]);
void vu_add_xyz(float output[4], const float left[4], const float right[4]);
void vu_outer_product_xyz(float output[4], const float left[4],
                          const float right[4]);
void offset_translation_along_direction(float output[4],
                                        const float origin[4],
                                        const float direction[4]);

#endif
