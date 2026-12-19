#include "m2c_prelude.h"

void FUN_00144a40(s32 a0, s32 a1, f32 f);

s32 FUN_002abdc0(void *arg0, void *arg1)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  FUN_00144a40(*((s32 *) (((s8 *) temp_v0) + 4)), 0, *((f32 *) temp_v0));
  return 1;
}


