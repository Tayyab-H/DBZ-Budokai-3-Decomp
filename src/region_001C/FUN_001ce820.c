#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001ce820(void *arg0, void *arg1)
{
  void *temp_a0;
  int new_var;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a0) + 4))) * 4;
  *((f32 *) (((s8 *) (*((void **) (((s8 *) (new_var + D_00470570)) + 0x8934)))) + 0x182c)) = (f32) (*((f32 *) (((s8 *) temp_a0) + 0)));
  return 1;
}

