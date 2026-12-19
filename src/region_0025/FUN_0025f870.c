#include "m2c_prelude.h"

void FUN_0020f260(f32 arg0, s32 arg1);

s32 FUN_0025f870(void *arg0, void *arg1)
{
  long new_var;
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = *((s32 *) (((s8 *) temp_v0) + 4));
  FUN_0020f260(*((f32 *) temp_v0), new_var);
  return 1;
}


