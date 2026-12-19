#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
u8 *register_priority_ordered_record();
extern u8 D_0044AE50[];
extern u8 D_0046F240[];
extern u8 D_0046F248[];
extern s32 D_0051CCE0[];
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];
extern void FUN_002ce0a0();
extern void FUN_002ce2a0();
extern void FUN_002ce3d0();
extern void FUN_002ce500();

void FUN_002ce690(void)
{
  u8 *temp_s2;
  u8 *temp_s1;
  u8 *temp_s0;
  u8 *temp_v0;
  u8 *dst;
  u8 *dst2;
  s32 i;
  s32 j;
  i = *D_0051CD20;
  j = *D_0051CCE0;
  temp_s2 = (u8 *) ((*D_0051CD14) + (i * 0x24));
  if ((FUN_002ce500 && FUN_002ce500) && FUN_002ce500)
  {
  }
  temp_s1 = ((i * 0x20) + (D_0044AE50 + (j * 0x5C))) + 0x1C;
  temp_v0 = register_priority_ordered_record(0x80000000, D_0046F240, *((s32 *) (temp_s2 + 0xC)), FUN_002ce0a0, FUN_002ce2a0);
  *((s32 *) (temp_v0 + 0x20)) = 0;
  *((s32 *) (temp_v0 + 0x20)) |= 0x10;
  *((s32 *) (temp_v0 + 0x20)) |= 0x200;
  temp_s0 = temp_v0 + 0x30;
  memset_001258f8(temp_s0, 0, 0x40);
  *((s32 *) temp_s0) = *((s32 *) (temp_s1 + 0x14));
  dst = temp_s0 + 0x30;
  /* VU0 macro code */
asm {
sqc2 vf0, 0(dst)
}
  temp_v0 = register_priority_ordered_record(0x83000000, D_0046F248, (*((s32 *) (temp_s2 + 0xC))) + 0x20, FUN_002ce3d0, FUN_002ce500);
  *((s32 *) (temp_v0 + 0x20)) = 0;
  *((s32 *) (temp_v0 + 0x20)) |= 0x40;
  temp_s0 = temp_v0 + 0x30;
  memset_001258f8(temp_s0, 0, 0x40);
  *((s32 *) temp_s0) = (*((s32 *) (temp_s1 + 0x14))) + 0x10;
  dst2 = temp_s0 + 0x30;
  /* VU0 macro code */
asm {
sqc2 vf0, 0(dst2)
}
}

