#include "m2c_prelude.h"

s32 FUN_002b0650(void *arg0)
{
  s8 *new_var;
  s32 temp_v0;
  temp_v0 = *((s32 *) (((s8 *) arg0) + 0x24));
  if (temp_v0 <= 0)
  {
    new_var = (s8 *) arg0;
    *((s32 *) (new_var + 0x10)) = 0;
    return 1;
  }
  *((s32 *) (new_var + 0x24)) = (s32) (temp_v0 - 1);
  return 3;
}

