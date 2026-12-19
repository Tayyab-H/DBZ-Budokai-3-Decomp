#include "m2c_prelude.h"

extern u8 *D_0047091C;

s32 FUN_002cb300(void)
{
  s64 *new_var2;
  s32 *new_var3;
  u8 *new_var;
  u8 *temp_a1;
  new_var = D_0047091C;
  new_var3 = (s32 *) (((s8 *) new_var) + 0x20);
  temp_a1 = new_var + 0x20;
  if ((*((s16 *) (((s8 *) new_var) + 0x32))) == 5)
  {
    *new_var3 = (s32) ((*new_var3) + 1);
  }
  if ((*((s16 *) (((s8 *) new_var) + 0x32))) == 6)
  {
    *((s32 *) (((s8 *) temp_a1) + 4)) = (s32) ((*((s32 *) (((s8 *) temp_a1) + 4))) + 1);
  }
  if (((*new_var3) > 0) && ((*((s32 *) (((s8 *) temp_a1) + 4))) > 0))
  {
    return 1;
  }
  return 0;
}



