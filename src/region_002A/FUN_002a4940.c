#include "m2c_prelude.h"

f32 FUN_002a1050();

s32 FUN_002a4940(void *arg0, void *arg1)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  *((s32 *) (((s8 *) arg1) + 0)) = FUN_002a1050(*((s32 *) (((s8 *) temp_v0) + 4)), *((s32 *) (((s8 *) temp_v0) + 0)), 0);
  return 1;
}

