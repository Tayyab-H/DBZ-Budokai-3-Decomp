#include "m2c_prelude.h"

s32 FUN_0020ee10();

s32 FUN_0025f050(void *arg0)
{
  s8 temp_v0;
  void *new_var;
  if (FUN_0020ee10(*((s8 *) (((s8 *) arg0) + 0x2A)), 1) != 0)
  {
    temp_v0 = *((s8 *) (((s8 *) arg0) + (0x2B & 0xFFFFFFFFFFFFFFFF)));
    temp_v0 = temp_v0;
    if (temp_v0 > 0)
    {
      *((s8 *) (((s8 *) arg0) + 0x2B)) = (s8) (temp_v0 - 1);
      if ((*((s8 *) (((s8 *) (new_var = arg0)) + 0x2B))) == 0)
      {
        *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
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




