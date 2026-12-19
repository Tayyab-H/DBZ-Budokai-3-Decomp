#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cf810(void *arg0, void *arg1)
{
  s32 new_var;
  void *temp_a0;
  s32 new_var2;
  void *temp_v1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_v1) + 8))) * 4;
  new_var2 = new_var + D_00470570;
  temp_a0 = *((void **) (((s8 *) new_var2) + 0x8934));
  new_var = *((s32 *) (((s8 *) temp_v1) + 0));
  *((s16 *) (((s8 *) temp_a0) + 0x1AD2)) = (s16) (*((s32 *) (((s8 *) temp_v1) + 4)));
  *((s16 *) (((s8 *) temp_a0) + 0x1AD4)) = (s16) new_var;
  return 1;
}


