#include "m2c_prelude.h"

M2C_UNK FUN_00290410();
extern u8 *D_005AA604[];

void FUN_00298da0(void)
{
  s32 var_s1;
  u8 *var_s0;
  var_s1 = 0;
  var_s0 = D_005AA604[0] + 0x80;
  do
  {
    FUN_00290410(var_s0);
    var_s1 += 1;
    *(s32 *) var_s0 = -1;
    var_s0 += 0x40;
  }
  while (var_s1 < 0x40);
}

