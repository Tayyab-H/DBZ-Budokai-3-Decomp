#include "m2c_prelude.h"

extern void FUN_002adb70();

s32 FUN_002addc0(void *arg0, void *arg1)
{
  void *temp_v1;
  s8 *new_var;
  new_var = (s8 *) arg0;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  if ((*((s32 *) (((s8 *) temp_v1) + 0))) != 0)
  {
    *((M2C_UNK **) (new_var + 0x14)) = &FUN_002adb70;
    *((s8 *) (((s8 *) arg0) + 0x28)) = (s8) (*((s32 *) (((s8 *) temp_v1) + 4)));
  }
  else
  {
    if ((*((M2C_UNK **) (((s8 *) arg0) + 0x14))) == (&FUN_002adb70))
    {
      *((M2C_UNK **) (new_var + 0x14)) = (void *) 0;
    }
  }
  return 1;
}

