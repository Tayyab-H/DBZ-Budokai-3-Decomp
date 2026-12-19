#include "m2c_prelude.h"

s32 FUN_00283bf0();
M2C_UNK FUN_00283c20();

void FUN_002b2d50(u8 *arg0)
{
  u8 *new_var;
  s32 var_v0;
  if (FUN_00283bf0() == 8)
  {
    new_var = arg0 + 0x30;
    var_v0 = *((s32 *) (((s8 *) arg0) + 0x34));
    if (var_v0 == 0)
    {
      var_v0 = 0;
    }
    *((s32 *) (((s8 *) arg0) + 0x1C)) = var_v0;
    *((s32 *) (((s8 *) new_var) + 4)) = 0;
    FUN_00283c20();
  }
}

