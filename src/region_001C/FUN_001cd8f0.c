#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cd8f0(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = (*((s8 *) (((s8 *) (*((void **) (((s8 *) (new_var + D_00470570)) + 0x8934)))) + 0x1ff8))) <= -1;
  return 1;
}

