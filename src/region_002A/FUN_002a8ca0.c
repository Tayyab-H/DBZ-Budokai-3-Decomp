#include "m2c_prelude.h"

s32 FUN_002a8ca0(s32 arg0)
{
  s32 var_v0;
  if (arg0 < 0x16)
  {
    return arg0;
  }
  if (arg0 < 0x1A)
  {
    var_v0 = arg0 + 5;
  }
  else
  {
    var_v0 = arg0 + 6;
  }
  return var_v0;
}

