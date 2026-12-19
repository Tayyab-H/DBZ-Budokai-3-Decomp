#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_001cdc00(void *arg0, void *arg1)
{
  int new_var;
  new_var = ((*((s32 **) (((s8 *) arg1) + 0x2C)))[1]) * 4;
  *((s32 *) (((s8 *) arg1) + 0)) = (s32) (*((s32 *) (((s8 *) (*((void **) (((s8 *) (new_var + D_00470570)) + 0x8934)))) + 0xb70)));
  return 1;
}

