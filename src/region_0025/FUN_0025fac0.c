#include "m2c_prelude.h"

s32 FUN_00245c50();
extern s32 D_00470570;
extern void FUN_0025fa60();

s32 FUN_0025fac0(u8 *arg0, u8 *arg1)
{
  s8 *new_var;
  int new_var2;
  *((s8 *) (((s8 *) arg0) + 0x28)) = (s8) (*(*((s32 **) (((s8 *) arg1) + 0x2C))));
  *((M2C_UNK **) (((s8 *) arg0) + 0x10)) = &FUN_0025fa60;
  new_var = (s8 *) arg0;
  new_var2 = (*((s8 *) (((s8 *) arg0) + 0x28))) * 4;
  if (FUN_00245c50(*((s32 *) (((s8 *) (new_var2 + D_00470570)) + 0x8934))) != 0)
  {
    *((M2C_UNK **) (new_var + 0x10)) = (void *) 0;
    return 1;
  }
  return 3;
}

