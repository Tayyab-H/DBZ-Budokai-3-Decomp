#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cd980(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) (*((s16 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) (new_var + D_00470570)) + 0x8934)))) + 0x1CF4)))) + 0x12)));
  return 1;
}

