#include "m2c_prelude.h"

M2C_UNK normalize_vector3_in_place();
extern s32 D_00454290[];
extern s32 D_00454294[];
extern s32 D_00454298[];
extern s32 D_0045429C[];

void set_render_source_vector(s32 arg0)
{
  if (arg0 != 0)
  {
    {
      u8 *vu_ptr0 = (u8 *) D_00454290;
      /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(vu_ptr0)
}
    }
    normalize_vector3_in_place(&D_00454294[-1]);
    return;
  }
  *D_00454290 = 0;
  *D_00454298 = 0;
  *D_00454294 = 0xBF800000;
  *D_0045429C = 0x3F800000;
}

