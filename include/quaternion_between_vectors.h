#ifndef DBZ3_QUATERNION_BETWEEN_VECTORS_H
#define DBZ3_QUATERNION_BETWEEN_VECTORS_H

/* Build the quaternion that rotates left toward right; vectors use xyzw. */
void build_half_angle_quaternion(float result[4], const float left[4],
                                 const float right[4]);

#endif
