#include "m2c_prelude.h"

extern u8 *D_004707E0;

void FUN_0026d530(s32 arg0, s32 arg1)
{
  s8 *new_var;
  s32 var_a1;
  var_a1 = arg1;
  switch (arg0)
  {
    case 1:
      var_a1 += 0x10;
      break;

    case 2:
      var_a1 += 0x30;
      break;

  }

  new_var = ((s8 *) D_004707E0) + 0x188;
  *((s32 *) (((s8 *) D_004707E0) + 0x190)) = var_a1;
  *((s32 *) new_var) = 0;
}

