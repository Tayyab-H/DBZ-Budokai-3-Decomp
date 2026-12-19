#include "m2c_prelude.h"

M2C_UNK FUN_00245c00();
extern s32 D_00470570;

s32 FUN_0025fb80(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  FUN_00245c00(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)));
  return 1;
}

