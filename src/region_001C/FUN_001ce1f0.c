#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001ce1f0(void *arg0, void *arg1)
{
  int new_var;
  void *temp_v1;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  temp_v1 = *((void **) (((s8 *) (new_var + D_00470570)) + 0x8934));
  *((f32 *) (((s8 *) temp_v1) + 0x17C0)) = (f32) (*((f32 *) (((s8 *) temp_v1) + 0x17C4)));
  return 1;
}

