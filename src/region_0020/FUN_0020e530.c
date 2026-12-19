#include "m2c_prelude.h"

M2C_UNK FUN_0013b2b0();
M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_00568C90[];
extern M2C_UNK D_0058A090[];

void FUN_0020e530(s32 arg0, s32 arg1, s32 arg2)
{
  u8 *temp_s1;
  u8 *temp_s1_2;
  u8 *temp_v1;
  u8 *temp_v1_2;
  switch (arg2)
  {
    case 0:
      temp_v1_2 = &(*D_00568C90);
      temp_s1 = temp_v1_2 + (arg0 * 0x2140);
      save_vu_matrix_and_load_optional(temp_s1 + 0x40);
      FUN_0013b2b0(arg1);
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
      return;

    return;
    case 1:
      temp_s1_2 = (&(*(temp_v1 = D_0058A090))) + (arg0 * 0xC0);
      save_vu_matrix_and_load_optional(temp_s1_2 + 0x50);
      FUN_0013b2b0(arg1);
      temp_v1_2 = temp_s1_2 + 0x50;
      /* VU0 macro code */
asm {
sqc2 vf28, 0(temp_v1_2)
sqc2 vf29, 0x10(temp_v1_2)
sqc2 vf30, 0x20(temp_v1_2)
sqc2 vf31, 0x30(temp_v1_2)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}

  }

}

