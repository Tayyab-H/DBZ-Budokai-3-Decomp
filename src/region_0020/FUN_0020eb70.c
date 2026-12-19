#include "m2c_prelude.h"

M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_00568C90[];

void FUN_0020eb70(s32 arg0, s32 arg1)
{
  u8 *temp_s1;
  u8 *temp_v1;
  temp_v1 = &(*D_00568C90);
  temp_s1 = temp_v1 + (arg0 * 0x2140);
  save_vu_matrix_and_load_optional(temp_s1 + 0x40);
  /* VU0 macro code */
asm {
lqc2 vf31, 0(arg1)
}
  temp_v1 = temp_s1 + 0x40;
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

