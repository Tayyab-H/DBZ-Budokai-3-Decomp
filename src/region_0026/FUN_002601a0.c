#include "m2c_prelude.h"

void * FUN_0020a720();

s32 FUN_002601a0(void *arg0, void *arg1)
{
  f32 new_var2[2];
  f32 new_var5;
  f32 new_var[2];
  f32 new_var3;
  f32 new_var4;
  f32 temp_f21;
  void *temp_v0;
  void *temp_v0_2;
  temp_v0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var5 = *((f32 *) (((s8 *) temp_v0) + 0xC));
  new_var4 = *((f32 *) (((s8 *) temp_v0) + 8));
  new_var3 = new_var5;
  new_var2[0] = new_var3;
  new_var[0] = new_var4;
  temp_f21 = *((f32 *) (((s8 *) temp_v0) + 4));
  new_var2[1] = *((f32 *) (((s8 *) temp_v0) + 0));
  new_var[1] = new_var2[0];
  temp_v0_2 = FUN_0020a720(*((s32 *) (((s8 *) temp_v0) + 0x10)));
  *((f32 *) (((s8 *) temp_v0_2) + 0)) = new_var[1];
  *((f32 *) (((s8 *) temp_v0_2) + 4)) = new_var[0];
  *((f32 *) (((s8 *) temp_v0_2) + 0x10)) = temp_f21;
  *((f32 *) (((s8 *) temp_v0_2) + 0x14)) = new_var2[1];
  return 1;
}


