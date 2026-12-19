#include "m2c_prelude.h"

extern u32 D_004E6560[];

u32 FUN_002a8c50(s32 arg0)
{
  u32 *new_var2;
  s32 var_a1;
  s32 var_v0;
  s32 var_v0_2;
  u32 *new_var;
  var_v0_2 = arg0 & 0xF;
  if (arg0 < 0)
  {
    var_a1 = var_v0_2 * 2;
    if (var_v0_2 != 0)
    {
      var_v0_2 -= 0x10;
      goto block_3;
    }
  }
  else
  {
    block_3:
    var_a1 = var_v0_2 * 2;

  }
  var_v0 = arg0 >> 4;
  if (arg0 < 0)
  {
    var_v0 = ((s32) (arg0 + 0xF)) >> 4;
  }
  new_var2 = (new_var = &D_004E6560[var_v0]);
  return ((u32) ((3 << var_a1) & (*new_var2))) >> var_a1;
}



