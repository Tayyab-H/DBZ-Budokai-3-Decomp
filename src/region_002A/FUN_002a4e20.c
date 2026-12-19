#include "m2c_prelude.h"

s32 FUN_002a13a0();
s32 FUN_002a13b0();
M2C_UNK FUN_002a13c0();

s32 FUN_002a4e20(void *arg0, u8 *arg1)
{
  s32 temp_v0;
  s32 var_s0;
  var_s0 = *(*((s32 **) (((s8 *) arg1) + 0x2C)));
  temp_v0 = FUN_002a13a0();
  if (temp_v0 <= var_s0)
  {
    var_s0 = temp_v0 - 1;
  }
  if (var_s0 < 0)
  {
    var_s0 += temp_v0;
  }
  if (FUN_002a13b0() < var_s0)
  {
    FUN_002a13c0(var_s0);
  }
  return 1;
}

