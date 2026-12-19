#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cb9b0(void *arg0, void *arg1)
{
  int new_var2;
  s32 *p;
  void *new_var;
  void *q;
  p = *((s32 **) (((s8 *) arg1) + 0x2C));
  new_var2 = p[1] * 4;
  new_var = *((void **) (((s8 *) (new_var2 + D_00470570)) + 0x8934));
  q = new_var;
  *((s16 *) (((s8 *) q) + 0x1AD6)) = p[0] != 0;
  return 1;
}

