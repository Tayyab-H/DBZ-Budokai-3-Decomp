#include "m2c_prelude.h"

extern s64 D_003F01C0[];
extern s64 D_003F01C8[];

s64 update_render_value_pair_a(s32 arg0, s64 arg1)
{
  int new_var;
  s32 var_a0;
  s32 var_a3;
  s64 var_v0;
  if (arg0 != 1)
  {
    var_a3 = (var_v0 = *D_003F01C0);
  }
  else
  {
    var_v0 = *D_003F01C8;
  }
  var_a0 = (var_a0 = arg0);
  var_a0 = var_a0 + 1;
  var_a3 = 0;
  goto check_8;
  loop_8:
  if (var_a0 & 1)
  {
    (&(*D_003F01C0))[var_a3] = arg1;
  }

  var_a3 += 1;
  var_a0 = var_a0 >> 1;
  ;
  check_8:
  if (var_a3 < 2)
  {
    goto loop_8;
  }

  return var_v0;
}







