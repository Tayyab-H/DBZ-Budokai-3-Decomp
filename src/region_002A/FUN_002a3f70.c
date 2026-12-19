#include "m2c_prelude.h"

void FUN_002a07d0(s32 arg0, s32 arg1, f32 arg2);

s32 FUN_002a3f70(void *arg0, void *arg1)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  FUN_002a07d0(*((s32 *) (((s8 *) temp_v0) + 8)), *((s32 *) (((s8 *) temp_v0) + 4)), *((f32 *) (((s8 *) temp_v0) + 0)));
  return 1;
}

