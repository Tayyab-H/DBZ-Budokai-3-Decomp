#include "m2c_prelude.h"

s32 FUN_002a1020();
extern void FUN_002a3e10();

s32 FUN_002a3e60(u8 *arg0, u8 *arg1)
{
  s8 *new_var;
  new_var = (s8 *) arg0;
  *((M2C_UNK **) (new_var + 0x10)) = &FUN_002a3e10;
  if (FUN_002a1020(*(*((s32 **) (((s8 *) arg1) + 0x2C)))) == 0)
  {
    *((M2C_UNK **) (new_var + 0x10)) = (void *) 0;
    return 1;
  }
  return 3;
}

