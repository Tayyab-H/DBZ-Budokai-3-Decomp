#include "m2c_prelude.h"

M2C_UNK invert_affine_matrix_or_current_vu_transform();
M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_0051D9B0[];
extern f32 D_0051D9C0[];
extern f32 D_0051D9C4[];
extern f32 D_0051D9C8[];
extern s32 D_0051D9CC[];
extern f32 D_0051D9D0[];
extern f32 D_0051D9D4[];
extern f32 D_0051D9D8[];
extern s32 D_0051D9DC[];

void FUN_00209e50(s32 arg0)
{
  f32 m[14];
  if (arg0 != 0)
  {
    u8 *vu_ptr0 = (u8 *) m;
    /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
lqc2 vf2, 0x10(arg0)
lqc2 vf3, 0x20(arg0)
lqc2 vf4, 0x30(arg0)
sqc2 vf1, 0(vu_ptr0)
sqc2 vf2, 0x10(vu_ptr0)
sqc2 vf3, 0x20(vu_ptr0)
sqc2 vf4, 0x30(vu_ptr0)
}
  }
  else
  {
    u8 *vu_ptr0 = (u8 *) m;
    /* VU0 macro code */
asm {
sqc2 vf28, 0(vu_ptr0)
sqc2 vf29, 0x10(vu_ptr0)
sqc2 vf30, 0x20(vu_ptr0)
sqc2 vf31, 0x30(vu_ptr0)
}
  }
  *D_0051D9C0 = m[1];
  *D_0051D9CC = 0x3F800000;
  *D_0051D9DC = 0x3F800000;
  *D_0051D9C4 = m[5];
  *D_0051D9C8 = m[9];
  *D_0051D9D0 = m[0];
  *D_0051D9D4 = m[4];
  *D_0051D9D8 = m[8];
  save_vu_matrix_and_load_optional(m);
  invert_affine_matrix_or_current_vu_transform(0);
  {
    u8 *vu_ptr0 = (u8 *) (&(*D_0051D9B0));
    /* VU0 macro code */
asm {
sqc2 vf31, 0(vu_ptr0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
  }
}

