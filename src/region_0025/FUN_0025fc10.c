#include "m2c_prelude.h"

M2C_UNK FUN_00245cc0();
extern s32 D_00470570;

s32 FUN_0025fc10(void *arg0, void *arg1)
{
  void *temp_a0;
  int new_var;
  temp_a0 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a0) + 4))) * 4;
  FUN_00245cc0(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)), *((s32 *) (((s8 *) temp_a0) + 0)));
  return 1;
}

