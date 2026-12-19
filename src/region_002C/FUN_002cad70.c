#include "m2c_prelude.h"

s32 FUN_002ca7d0(u8 *a, s64 *b);
extern s64 D_00470140;
extern u8 **D_0047091C;

s32 FUN_002cad70(void)
{
  s64 sp28;
  s64 *p;
  s32 *temp_s0;
  u8 *temp_v1;
  u8 *a0;
  p = &sp28;
  if ((a0 && a0) && a0)
  {
  }
  *p = D_00470140;
  temp_s0 = (s32 *) (((u8 *) D_0047091C) + 0x20);
  temp_v1 = *D_0047091C;
  a0 = temp_v1 + 0x1360;
  if ((temp_v1[0xCB2] == 1) && (FUN_002ca7d0(a0, p) != 0))
  {
    *temp_s0 += 1;
  }
  return (*temp_s0) >= 1;
}

