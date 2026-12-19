#include "m2c_prelude.h"
M2C_UNK FUN_00290410();
extern s32 D_005AA604[4];
void FUN_00298c40(s32 arg0)
{
  s32 *var_s0;
  s32 var_a1;
  s32 new_var;
  var_a1 = 0;
  var_a1 = (var_a1 = 0);
  var_s0++;
  var_s0--;
  var_s0 = (s32 *) (D_005AA604[0] + 0x80);
  new_var = arg0;
  loop_1:
  if ((*var_s0) == new_var)
  {
    if ((new_var && D_005AA604[0]) && new_var)
    {
    }
    new_var = arg0;
  }
  else
  {
    var_a1 += 1;
    var_s0 += 0x10;
    if (var_a1 >= 0x40)
    {
      var_s0 = (void *) 0;
    }
    else
    {
      goto loop_1;
    }
  }
  if (var_s0 != ((void *) 0))
  {
    FUN_00290410(var_s0, var_a1);
    *var_s0 = -1;
  }
}
