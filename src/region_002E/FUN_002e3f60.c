#include "m2c_prelude.h"

extern void *D_00470944;

void FUN_002e3f60(s32 arg0, s32 arg1, s32 arg2)
{
  s32 *new_var;
  s8 *new_var2;
  s32 *new_var3;
  new_var2 = (s8 *) D_00470944;
  new_var3 = (s32 *) (((s8 *) D_00470944) + 0x50);
  *((s32 *) (new_var2 + 0x4C)) = arg0;
  new_var = (s32 *) (new_var2 + 0x5C);
  *((s32 *) (new_var2 + 0x58)) = arg2;
  *new_var3 = arg1;
  *new_var = 1;
}

