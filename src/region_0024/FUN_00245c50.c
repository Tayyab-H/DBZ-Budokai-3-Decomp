#include "m2c_prelude.h"

extern u8 *D_0046FE4C;

s32 FUN_00245c50(u8 *arg0)
{
  u8 *temp_v0;
  s8 *new_var;
  u8 *temp_v0_2;
  temp_v0 = D_0046FE4C + ((*((s32 *) (((s8 *) arg0) + 0x1350))) * 0x480);
  new_var = ((s8 *) temp_v0) + 0x270;
  if ((*((s32 *) (((s8 *) temp_v0) + 0x284))) != 0)
  {
    return 1;
  }
  temp_v0_2 = *((u8 **) new_var);
  if ((temp_v0_2 != ((u8 *) 0)) && ((*((s16 *) (((s8 *) temp_v0_2) + 4))) == 3))
  {
    return 1;
  }
  return 0;
}

