#include "m2c_prelude.h"

extern void *D_0047091C;

s32 FUN_002cadf0(void)
{
  s32 *new_var;
  s32 *new_var2;
  s16 temp_v1;
  ;
  new_var2 = (s32 *) (((s8 *) D_0047091C) + 0x20);
  new_var = new_var2;
  if (((*((s16 *) (((s8 *) D_0047091C) + 0x32))) == 0x1F) || ((*((s16 *) (((s8 *) D_0047091C) + 0x32))) == 0x20))
  {
    *new_var2 = (s32) ((*new_var) + 1);
  }
  if ((*new_var2) >= 3)
  {
    return 1;
  }
  return 0;
}

