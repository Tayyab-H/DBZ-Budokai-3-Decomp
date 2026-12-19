#include "m2c_prelude.h"

extern s32 D_00470900;

s32 FUN_002b4c80(s32 arg0)
{
  s32 var_v0;
  int new_var;
  var_v0 = 9;
  if (D_00470900 != 0)
  {
    new_var = (arg0 >> 1) * 0x1C8;
    var_v0 = *((s32 *) (((s8 *) (new_var + D_00470900)) + 0x54));
  }
  return var_v0;
}

