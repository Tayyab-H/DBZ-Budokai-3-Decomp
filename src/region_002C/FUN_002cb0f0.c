#include "m2c_prelude.h"

extern u8 *D_0047091C;

s32 FUN_002cb0f0(void)
{
  s8 *new_var2;
  s32 temp_a0;
  s32 temp_a0_2;
  int new_var;
  u8 *temp_a1_2;
  u8 *temp_a2;
  u8 *temp_v0;
  u8 *temp_v1;
  u32 *temp_v1_2;
  s32 temp_a1;
  temp_v0 = D_0047091C + 0x20;
  new_var2 = (s8 *) temp_v0;
  temp_v1 = *((u8 **) (((s8 *) D_0047091C) + 0));
  temp_a2 = temp_v1 + 0x1360;
  if ((*((u8 *) (((s8 *) temp_v1) + 0xCB2))) == 1)
  {
    temp_a1 = *((s32 *) (((s8 *) temp_a2) + 0x3FC));
    ;
    if ((*((s32 *) (((s8 *) temp_a2) + 0x400))) != temp_a1)
    {
      temp_v1_2 = temp_a2 + (temp_a1 * 0x10);
      temp_v1 = temp_v1_2;
      temp_a1_2 = temp_v1 + 0x1F8;
      if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_v1_2) + 0x204)))) + 2))) == 1)
      {
        temp_a0 = *((s32 *) (((s8 *) temp_a1_2) + 8));
        if ((*((s32 *) (((s8 *) D_0047091C) + 0x20))) < temp_a0)
        {
          *((s32 *) (((s8 *) D_0047091C) + 0x20)) = temp_a0;
          *((s32 *) (new_var2 + 4)) = (s32) ((*((s32 *) (new_var2 + 4))) + 1);
        }
      }
      if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_a1_2) + 0xC)))) + 2))) == 2)
      {
        temp_v1_2 = (s32 *) (((s8 *) temp_a1_2) + 8);
        temp_a0_2 = *temp_v1_2;
        if ((*((s32 *) (new_var2 + 8))) < temp_a0_2)
        {
          *((s32 *) (new_var2 + 8)) = temp_a0_2;
          *((s32 *) (new_var2 + 0xC)) = (s32) ((*((s32 *) (new_var2 + 0xC))) + 1);
        }
      }
    }
  }
  if (((*((s32 *) (new_var2 + 4))) > 0) && ((*((s32 *) (new_var2 + 0xC))) > 0))
  {
    return 1;
  }
  return 0;
}


