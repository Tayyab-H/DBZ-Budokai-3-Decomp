#include "m2c_prelude.h"

M2C_UNK rotate_loaded_vu_matrix_pair_about_y();
M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_003F0800[];

void build_character_animation_matrix(u8 *arg0, u8 *arg1)
{
  arg1 = arg1;
  if (arg1 == ((void *) 0))
  {
    arg1 = arg0;
  }
  save_vu_matrix_and_load_optional(&(*D_003F0800));
  {
    u8 *vu_ptr0 = (u8 *) (arg0 + 0x40);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
  }
  rotate_loaded_vu_matrix_pair_about_y(*((s32 *) (((s8 *) arg0) + 0x17A4)));
  /* VU0 macro code */
asm {
sqc2 vf28, 0(arg1)
sqc2 vf29, 0x10(arg1)
sqc2 vf30, 0x20(arg1)
sqc2 vf31, 0x30(arg1)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
}

