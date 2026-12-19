#include "m2c_prelude.h"

M2C_UNK FUN_002ecfd0();
M2C_UNK FUN_002ee1c0();
s64 FUN_002f4a80();
M2C_UNK FUN_002f4a90();
extern void FUN_002ef7c0();

void FUN_002ef440(void *arg0)
{
  void *var_v1;
  s8 *new_var;
  void *temp_s0;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x30));
  new_var = (s8 *) temp_s0;
  FUN_002ee1c0(temp_s0);
  FUN_002ecfd0(temp_s0, 1);
  if ((((s64) (FUN_002f4a80(*((s32 *) (new_var + 0x58))) << 0x30)) >> 0x30) == 4)
  {
    FUN_002f4a90(*((s32 *) (new_var + 0x58)));
    var_v1 = &FUN_002ef7c0;
    *((s32 *) (((s8 *) temp_s0) + 0x58)) = 0;
    if ((&FUN_002ef7c0) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

