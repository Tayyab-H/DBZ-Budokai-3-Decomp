#include "m2c_prelude.h"

extern u8 *D_0047091C;

s32 FUN_002cb1d0(void)
{
  u8 *temp_a1;
  u8 *new_var;
  new_var = D_0047091C;
  temp_a1 = new_var + 0x20;
  if ((*((s16 *) (((s8 *) new_var) + 0x32))) == 7)
  {
    *((s32 *) (((s8 *) new_var) + 0x20)) = (s32) ((*((s32 *) (((s8 *) new_var) + 0x20))) + 1);
  }
  if ((*((s16 *) (((s8 *) new_var) + 0x32))) == 8)
  {
    *((s32 *) (((s8 *) temp_a1) + 4)) = (s32) ((*((s32 *) (((s8 *) temp_a1) + 4))) + 1);
  }
  if (((*((s32 *) (((s8 *) temp_a1) + 0))) >= 2) && ((*((s32 *) (((s8 *) temp_a1) + 4))) >= 2))
  {
    return 1;
  }
  return 0;
}

