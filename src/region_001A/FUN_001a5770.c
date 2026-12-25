#include "m2c_prelude.h"

typedef struct ViewChannelSample ViewChannelSample;
void FUN_0012e100(f32, ViewChannelSample *, s32, s32);
void add_xyz_vector_to_adjacent_pair(void *, void *);
void pop_vu_register_states(s32);
void push_vu_register_state(void *);
void rotate_loaded_vu_matrix_pair_about_y(s32);
extern u8 D_003F0800[];
extern u8 *D_00470570;

void FUN_001a5770(void)
{
  f32 a;
  f32 b;
  u8 *p;
  u8 *pair;
  u8 *state;
  u8 *dst;
  u8 *src;
  a = *((f32 *) (D_00470570 + 0x1DC));
  p = D_00470570 + 0xA0;
  b = *((f32 *) (D_00470570 + 0x240));
  pair = p + 0xB0;
  state = p + 0x160;
  if (!(a <= b))
  {
    if ((*((s32 *) (state + 0x30))) & 4)
    {
      *((f32 *) (p + 0x13C)) = a - b;
    }
    else
    {
      *((f32 *) (p + 0x13C)) = b;
    }
  }
  FUN_0012e100(*((f32 *) (p + 0x13C)), (ViewChannelSample *)pair, *((s32 *) (state + 0x34)), *((s32 *) (state + 0x38)));
  if ((*((s32 *) (state + 0x30))) & 8)
  {
    push_vu_register_state(D_003F0800);
    rotate_loaded_vu_matrix_pair_about_y((s32) (65536.0f * ((*((f32 *) (state + 0x4C))) / 360.0f)));
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(pair)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(pair)
}
    src = pair + 0x10;
    dst = pair + 0x10;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddz.xyz vf1, vf30, vf1z
sqc2 vf1, 0(dst)
}
    pop_vu_register_states(1);
  }
  add_xyz_vector_to_adjacent_pair(pair, state + 0x10);
}

