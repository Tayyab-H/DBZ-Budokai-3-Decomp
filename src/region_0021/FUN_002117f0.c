#include "m2c_prelude.h"

/* FUN_0020b600(slot) takes the effect slot, but retail calls it right after FUN_0020bdb0(slot)
   without setting $a0 again: that leaf leaves the slot in $a0. The call below reproduces this;
   the declaration is left without a prototype so it claims nothing about the parameter. */
void FUN_0020b600();
void FUN_0020bdb0(u8 *);
void FUN_0020ccf0(s32, s32 *);
s32 find_motion_factory_entry(s32, s32 *);
void save_vu_matrix_and_load_optional(u8 *);
void transform_vectors_with_vu_matrix(s32);
extern s32 D_00470570;
extern u8 D_00568C90[];

void FUN_002117f0(u8 *arg0)
{
  s32 sp40[8];
  u8 *s2;
  u8 *s1;
  u8 *s0;
  u8 *t;
  u8 *temp_v0;
  u8 *temp_v0_2;
  s32 idx;
  s2 = arg0 + 0x20;
  s1 = (u8 *)(D_00470570 + *(s16 *)(arg0 + 0x1C) * 0x2020) + 0x830;
  s0 = D_00568C90 + *(s16 *)(arg0 + 0x66) * 0x2140;
  FUN_0020ccf0(*(s16 *)(arg0 + 0x5C), sp40);
  if (*(s32 *)(s0 + 0x94) != 0 && *(s32 *)(s0 + 0x9C) != 0)
  {
  if (*(s32 *)(s2 + 0x2C) & 0x80)
  {
    FUN_0020ccf0(*(s16 *)(s2 + 0x3C), sp40);
    if (*(s16 *)(s2 + 0x4C) != 0)
    {
      idx = find_motion_factory_entry(*(s32 *)(*(u8 **)(*(u8 **)(s1 + 0x1354) + 0xB88) + 4), sp40);
      t = *(u8 **)(s1 + 0x1354);
      save_vu_matrix_and_load_optional(t);
      transform_vectors_with_vu_matrix(*(s32 *)(*(u8 **)(t + 0xB88) + 0x408) + (idx << 6));
      temp_v0 = s0 + 0x40;
        /* VU0 macro code */
asm {
sqc2 vf28, 0(temp_v0)
sqc2 vf29, 0x10(temp_v0)
sqc2 vf30, 0x20(temp_v0)
sqc2 vf31, 0x30(temp_v0)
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
      temp_v0_2 = s0 + 0x40;
        /* VU0 macro code */
asm {
sqc2 vf28, 0(temp_v0_2)
sqc2 vf29, 0x10(temp_v0_2)
sqc2 vf30, 0x20(temp_v0_2)
sqc2 vf31, 0x30(temp_v0_2)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    }
  }
  FUN_0020bdb0(s0);
  FUN_0020b600();
  }
}
