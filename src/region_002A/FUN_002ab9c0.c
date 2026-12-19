#include "m2c_prelude.h"

extern void FUN_002ab690();

s32 FUN_002ab9c0(void *arg0, void *arg1)
{
  s8 *new_var;
  void *temp_v1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  if ((*((s32 *) (((s8 *) temp_v1) + 0))) != 0)
  {
    new_var = (s8 *) arg0;
    *((M2C_UNK **) (new_var + 0x14)) = &FUN_002ab690;
    *((s8 *) (new_var + 0x28)) = (s8) (*((s32 *) (((s8 *) temp_v1) + 4)));
  }
  else
  {
    if ((*((M2C_UNK **) (new_var + 0x14))) == (&FUN_002ab690))
    {
      *((M2C_UNK **) (new_var + 0x14)) = (void *) 0;
    }
  }
  return 1;
}

