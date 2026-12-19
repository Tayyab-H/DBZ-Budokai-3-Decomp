#include "m2c_prelude.h"

s32 FUN_00245c50();
extern s32 D_00470570;

s32 FUN_0025fa60(u8 *arg0)
{
  int new_var;
  new_var = (*((s8 *) (((s8 *) arg0) + 0x28))) * 4;
  if (FUN_00245c50(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934))) != 0)
  {
    *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
    return 1;
  }
  return 3;
}

