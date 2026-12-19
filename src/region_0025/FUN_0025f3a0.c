#include "m2c_prelude.h"

s32 FUN_0020ef80();

s32 FUN_0025f3a0(void *arg0)
{
  s8 temp_v0;
  s8 *new_var;
  if (FUN_0020ef80(*((s8 *) (((s8 *) arg0) + 0x2A)), 1) != 0)
  {
    temp_v0 = *((s8 *) (((s8 *) arg0) + 0x2B));
    if (temp_v0 > 0)
    {
      new_var = (s8 *) arg0;
      *((s8 *) (new_var + 0x2B)) = (s8) (temp_v0 - 1);
      if ((*((s8 *) (new_var + 0x2B))) == 0)
      {
        arg0 = arg0;
        *((s32 *) (new_var + 0x10)) = 0;
        return 1;
      }
    }
  }
  if (arg0)
  {
    return 3;
  }
  else
  {
    return 3;
  }
}




