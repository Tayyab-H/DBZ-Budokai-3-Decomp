#include "m2c_prelude.h"

M2C_UNK FUN_00288500();
extern M2C_UNK D_0028DF10[];
extern f32 D_00470884;

void FUN_0028de30(u8 *arg0)
{
  M2C_UNK *var_v1;
  f32 temp_f1;
  temp_f1 = D_00470884 - 0.05f;
  if ((D_00470884 = temp_f1) <= 0.0f)
  {
    var_v1 = D_0028DF10;
    D_00470884 = 0.0f;
    *(M2C_UNK **)(arg0 + 0x1C) = var_v1 == 0 ? 0 : var_v1;
    return;
  }
  FUN_00288500();
}

