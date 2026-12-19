#include "m2c_prelude.h"

M2C_UNK FUN_0020e210();

s32 FUN_0025db70(void *arg0, void *arg1)
{
  void *temp_v0;
  unsigned long new_var;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = *((s32 *) (((s8 *) temp_v0) + 0));
  FUN_0020e210(*((s32 *) (((s8 *) temp_v0) + 4)), new_var);
  return 1;
}

