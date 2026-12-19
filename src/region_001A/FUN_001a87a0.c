#include "m2c_prelude.h"

#include "projection_scale.h"
M2C_UNK memcpy_00125740();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK transform_view_direction_and_accumulate();
extern u8 *D_00470570;

void FUN_001a87a0(void)
{
  s8 *new_var;
  ViewTransformRecord sp30;
  u8 *temp_s0;
  u8 *temp_s1;
  u8 *temp_v1;
  temp_s1 = D_00470570;
  temp_s0 = temp_s1 + 0xA0;
  new_var = (s8 *) temp_s1;
  save_vu_matrix_and_load_optional(0);
  memcpy_00125740(&sp30, *((s32 *) (new_var + 0x264)), 0x40);
  transform_view_direction_and_accumulate(&sp30, temp_s0 + 0x1B0);
  compute_projection_scale_and_apply_view((ProjectionScaleOutput *)temp_s1, &sp30, 480.0f);
  temp_v1 = temp_s1 + 0x60;
  /* VU0 macro code */
asm {
sqc2 vf28, 0(temp_v1)
sqc2 vf29, 0x10(temp_v1)
sqc2 vf30, 0x20(temp_v1)
sqc2 vf31, 0x30(temp_v1)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
}

