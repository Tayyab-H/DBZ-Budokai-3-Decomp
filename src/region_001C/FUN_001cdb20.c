#include "m2c_prelude.h"

extern void **D_00470570;

s32 FUN_001cdb20(void *arg0, void *arg1)
{
  f32 var_f0;
  void *temp_v0;
  temp_v0 = ((void **)((u8 *)D_00470570 + 0x8934))[*(*((s32 **) (((s8 *) arg1) + 0x2C)))];
  if (*((f32 *) (((s8 *) temp_v0) + 0x1A40)) > 0.0f)
  {
    var_f0 = *((f32 *) (((s8 *) temp_v0) + 0x17D4));
  }
  else
  {
    var_f0 = *((f32 *) (((s8 *) temp_v0) + 0x17D0));
  }
  *((s32 *) arg1) = (s32) var_f0;
  return 1;
}
