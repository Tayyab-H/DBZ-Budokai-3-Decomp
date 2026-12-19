#include "m2c_prelude.h"

M2C_UNK FUN_0020e8f0();
extern s32 D_00470570;

s32 FUN_0025e150(void *arg0, void *arg1)
{
  void *temp_a1;
  int new_var;
  temp_a1 = *((void **) (((s8 *) arg1) + 0x2C));
  new_var = (*((s32 *) (((s8 *) temp_a1) + 4))) * 4;
  FUN_0020e8f0(*((s32 *) (((s8 *) temp_a1) + 8)), *((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)), *((s32 *) (((s8 *) temp_a1) + 0)));
  return 1;
}

