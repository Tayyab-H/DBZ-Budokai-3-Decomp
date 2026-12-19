#include "m2c_prelude.h"

extern void *D_00470570;

void FUN_001b05e0(s32 arg0, f32 fparg0, f32 fparg1)
{
  f32 var_f0;
  f32 var_f0_2;
  f32 var_f12;
  void *new_var;
  f32 var_f13;
  var_f12 = fparg0;
  new_var = D_00470570;
  if (arg0 == 0)
  {
    var_f0 = *((f32 *) (((s8 *) D_00470570) + 0x8920));
    if (!(var_f0 <= var_f12))
    {
      var_f13 = fparg1;
    }
    else
    {
      var_f0 = var_f12;
    }
    var_f12 = var_f0;
    var_f0_2 = *((f32 *) (((s8 *) new_var) + 0x8924));
    if (!(var_f0_2 <= var_f13))
    {
      new_var = D_00470570;
    }
    else
    {
      var_f0_2 = var_f13;
    }
    var_f13 = var_f0_2;
  }
  *((f32 *) (((s8 *) new_var) + 0x8920)) = var_f12;
  *((f32 *) (((s8 *) new_var) + 0x8924)) = var_f13;
}


