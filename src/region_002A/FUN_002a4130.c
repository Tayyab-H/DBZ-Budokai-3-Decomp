#include "m2c_prelude.h"

M2C_UNK FUN_002a09c0();
s32 FUN_002a1380();
extern M2C_UNK D_005AB610[];

s32 FUN_002a4130(s32 **arg0)
{
  s32 var_s0 = 0;
  s32 var_s1 = 0;
  if (0 < FUN_002a1380())
  {
    do
    {
      FUN_002a09c0(*((s32 *) (((s8 *) (var_s0 + ((&(*D_005AB610)) + ((*(*arg0)) * 0x3C)))) + 0x10)));
      var_s0 += 0x6;
      var_s1 += 1;
    }
    while (var_s1 < FUN_002a1380());
  }
  return 1;
}

