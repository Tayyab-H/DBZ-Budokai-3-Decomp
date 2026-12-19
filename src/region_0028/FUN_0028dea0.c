#include "m2c_prelude.h"

M2C_UNK FUN_00288500();
M2C_UNK FUN_0028d810();
extern f32 D_00470884;

void FUN_0028dea0(u8 *arg0)
{
  M2C_UNK (*var_v0)();
  f32 temp_f1;
  temp_f1 = (D_00470884 = D_00470884 + 0.05f);
  if (!(temp_f1 < 1.0f))
  {
    var_v0 = FUN_0028d810;
    D_00470884 = 1.0f;
    if (FUN_0028d810 == ((void *) 0))
    {
      var_v0 = (void *) 0;
    }
    *((M2C_UNK (**)()) (((s8 *) arg0) + 0x1C)) = var_v0;
    FUN_0028d810();
    return;
  }
  FUN_00288500();
}

