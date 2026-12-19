#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cb9f0(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  *((f32 *) (((s8 *) arg1) + 0x40)) = (f32) (*((f32 *) (((s8 *) (*((void **) (((s8 *) (new_var + D_00470570)) + 0x8934)))) + 0x1AD8)));
  return 1;
}

