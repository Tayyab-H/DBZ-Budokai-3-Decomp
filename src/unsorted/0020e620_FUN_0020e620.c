#include "m2c_prelude.h"

extern void save_vu_matrix_and_load_optional(const void *);
extern u8 D_00568C90[];
extern u8 D_0058A090[];

void FUN_0020e620(s32 arg0, const f32 *arg1, s32 arg2)
{
  u8 *temp_s1;
  u8 *temp_s1_2;
  u8 *temp_v1;
  u8 *temp_v1_2;
  switch (arg2)
  {
    case 0:
      temp_s1 = (temp_v1 = &(*D_00568C90)) + (arg0 * 0x2140);
      save_vu_matrix_and_load_optional(temp_s1 + 0x40);
      /* VU0 macro code */
asm {
lqc2 vf1, 0(arg1)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddaz.xyzw ACC, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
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
      return;

    case 1:
      temp_v1 = &(*D_0058A090);
      temp_s1_2 = temp_v1 + (arg0 * 0xC0);
      save_vu_matrix_and_load_optional(temp_s1_2 + 0x50);
      /* VU0 macro code */
asm {
lqc2 vf1, 0(arg1)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddaz.xyzw ACC, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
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
