#include "m2c_prelude.h"

#include "vu_matrix_state.h"
#include "vector_math.h"
extern u8 D_00568C90[];

void FUN_002115a0(u8 *arg0)
{
  f32 sp30[4] __attribute__((aligned(16)));
  u8 *temp_s0;
  u8 *temp_s1;
  f32 *dest;
  f32 scale;
  const f32 *source;
  temp_s0 = arg0 + 0x20;
  dest = sp30;
  scale = *(const f32 *)(temp_s0 + 0x30);
  source = (const f32 *)(temp_s0 + 0x10);
  (void)scale_normalize_xyz_copy_and_return_length(scale, dest, source);
  {
    u8 *vu_ptr0 = (u8 *) sp30;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_s0)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_s0)
}
  }
  temp_s1 = D_00568C90 + *(const s16 *)(temp_s0 + 0x46) * 0x2140 + 0x40;
  save_vu_matrix_and_load_optional(temp_s1);
  /* VU0 macro code */
asm {
lqc2 vf31, 0(temp_s0)
sqc2 vf28, 0(temp_s1)
sqc2 vf29, 0x10(temp_s1)
sqc2 vf30, 0x20(temp_s1)
sqc2 vf31, 0x30(temp_s1)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
}
