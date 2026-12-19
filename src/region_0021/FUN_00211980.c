#include "m2c_prelude.h"

M2C_UNK FUN_0020ba60();
M2C_UNK FUN_0020bdb0();
M2C_UNK FUN_0020ccf0();
s32 find_motion_factory_entry();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK transform_vectors_with_vu_matrix();
extern s32 D_00470570;
extern u8 D_00568C90[];

void FUN_00211980(u8 *arg0)
{
  s32 sp40[8];
  u8 *s2;
  u8 *s1;
  u8 *s0;
  u8 *p;
  u8 *q;
  s32 idx;
  s2 = arg0 + 0x20;
  s1 = (u8 *)(D_00470570 + (*(s16 *)(arg0 + 0x1C)) * 0x2020) + 0x830;
  s0 = D_00568C90 + (*(s16 *)(arg0 + 0x66)) * 0x2140;
  if (*(s32 *)(s0 + 0x94) != 0)
  {
    if (*(s32 *)(s2 + 0x2C) & 0x80)
    {
      FUN_0020ccf0(*(s16 *)(s2 + 0x3C), sp40);
      if (*(s16 *)(s2 + 0x4C) != 0)
      {
        idx = find_motion_factory_entry(*(s32 *)(*(u8 **)(*(u8 **)(s1 + 0x1354) + 0xB88) + 4), sp40);
        s1 = *(u8 **)(s1 + 0x1354);
        save_vu_matrix_and_load_optional(s1);
        transform_vectors_with_vu_matrix(*(s32 *)(*(u8 **)(s1 + 0xB88) + 0x408) + (idx << 6));
        p = s0 + 0x40;
        /* VU0 macro code */
asm {
sqc2 vf28, 0(p)
sqc2 vf29, 0x10(p)
sqc2 vf30, 0x20(p)
sqc2 vf31, 0x30(p)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
      }
      else
      {
        idx = find_motion_factory_entry(*(s32 *)(*(u8 **)(s1 + 0xB88) + 4), sp40);
        save_vu_matrix_and_load_optional(s1);
        transform_vectors_with_vu_matrix(*(s32 *)(*(u8 **)(s1 + 0xB88) + 0x408) + (idx << 6));
        q = s0 + 0x40;
        /* VU0 macro code */
asm {
sqc2 vf28, 0(q)
sqc2 vf29, 0x10(q)
sqc2 vf30, 0x20(q)
sqc2 vf31, 0x30(q)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
      }
    }
    FUN_0020bdb0(s0);
    FUN_0020ba60();
  }
}
