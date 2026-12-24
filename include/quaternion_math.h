#ifndef DBZB3_QUATERNION_MATH_H
#define DBZB3_QUATERNION_MATH_H

void multiply_quaternion_xyzw(float result[4], const float left[4],
                              const float right[4]);
void apply_quaternion_sandwich_with_optional_offset(
    float result[4], const float value[4], const float rotation[4],
    const float *offset);

#endif
