#include "m2c_prelude.h"

extern void FUN_0028e5d0();

void FUN_0028eb40(void *arg0, s32 arg1, M2C_UNK *arg2, s32 arg3)
{
  M2C_UNK *var_a2;
  M2C_UNK *var_v1;
  var_a2 = arg2;
  *((s32 *) (((s8 *) arg0) + 0x30)) = arg1;
  *((s32 *) (((s8 *) arg0) + 0x34)) = arg3;
  if (var_a2 == ((void *) 0))
  {
    var_a2 = *((M2C_UNK **) (((s8 *) arg0) + 0x1C));
  }
  *((M2C_UNK **) (((s8 *) (((u8 *) arg0) + 0x30)) + 8)) = var_a2;
  var_v1 = (M2C_UNK *) (&FUN_0028e5d0);
  if ((&FUN_0028e5d0) == ((void *) 0))
  {
    var_v1 = (void *) 0;
  }
  *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
}

