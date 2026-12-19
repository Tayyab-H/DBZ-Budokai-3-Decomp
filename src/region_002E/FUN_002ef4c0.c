#include "m2c_prelude.h"

s32 FUN_002e3ed0();
M2C_UNK FUN_002e3ef0();
M2C_UNK FUN_002ecfd0();
M2C_UNK FUN_002ee1c0();
extern void FUN_002ef7c0();

void FUN_002ef4c0(void *arg0)
{
  M2C_UNK *var_v1;
  s32 temp_s0;
  temp_s0 = *((s32 *) (((s8 *) arg0) + 0x30));
  FUN_002ee1c0(temp_s0);
  FUN_002ecfd0(temp_s0, 1);
  if (FUN_002e3ed0() > (3 - 1))
  {
    FUN_002e3ef0();
    var_v1 = (M2C_UNK *) (&FUN_002ef7c0);
    if ((&FUN_002ef7c0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

