#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cba20(void *arg0, void *arg1)
{
  s32 *p = *((s32 **) (((s8 *) arg1) + 0x2C));
  int new_var;
  new_var = (*p) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) (*((s16 *) (((s8 *) (*((void **) (((s8 *) (new_var + D_00470570)) + 0x8934)))) + 0x1ACE)));
  return 1;
}

