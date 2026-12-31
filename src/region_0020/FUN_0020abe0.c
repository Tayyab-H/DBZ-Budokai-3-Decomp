#include "m2c_prelude.h"
u32 advance_pseudorandom_state(s32);
f32 cosf_0011f220(f32);
f32 sinf_0011f4c0(f32);
static inline float sqrt_v(float x) { float r; /* EE FPU sqrt primitive */ asm volatile { sqrt.s r, x } return r; }
f32 normalize_vector3_in_place(f32 *);

void FUN_0020abe0(f32 *arg0, f32 cone_angle)
{
  f32 y;
  f32 radius;
  f32 angle;
  y = cosf_0011f220(cone_angle);
  y = y + (((1.0f - y) * ((f32) ((u32) (advance_pseudorandom_state(8) & 0xFF)))) / 255.0f);
  angle = 6.2831855f * (((f32) ((u32) (advance_pseudorandom_state(8) & 0xFF))) / 255.0f);
  radius = sqrt_v(1.0f - (y * y));
  arg0[0] = radius * cosf_0011f220(angle);
  arg0[1] = y;
  arg0[2] = radius * sinf_0011f4c0(angle);
  arg0[3] = 1.0f;
  normalize_vector3_in_place(arg0);
}

