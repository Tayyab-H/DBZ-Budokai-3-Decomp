#include "m2c_prelude.h"

extern void FUN_0025eaf0();

s32 FUN_0025eb10(void *arg0, void *arg1)
{
  s8 *new_var2;
  s8 *new_var;
  void *temp_v0;
  s32 new_var3;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (s8 *) arg0;
  new_var2 = ((s8 *) temp_v0) + 4;
  new_var3 = *((s32 *) new_var2);
  if ((*((s32 *) (((s8 *) temp_v0) + 0))) != 0)
  {
    *((M2C_UNK **) (new_var + 0x14)) = &FUN_0025eaf0;
    *((s8 *) (new_var + 0x28)) = (s8) new_var3;
  }
  else
  {
    if ((*((M2C_UNK **) (new_var + 0x14))) == (&FUN_0025eaf0))
    {
      *((M2C_UNK **) (((s8 *) arg0) + 0x14)) = (void *) 0;
    }
  }
  return 1;
}

