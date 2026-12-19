#include "m2c_prelude.h"

void FUN_0025a3a0(s32 arg0, float arg1, float arg2);

s32 FUN_0025af40(void *arg0, void *arg1)
{
  long new_var;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = *((s32 *) (((s8 *) temp_v0) + 8));
  FUN_0025a3a0(new_var, *((float *) (((s8 *) temp_v0) + 4)), *((float *) (((s8 *) temp_v0) + 0)));
  return 1;
}

