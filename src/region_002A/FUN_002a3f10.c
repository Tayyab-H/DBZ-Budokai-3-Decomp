#include "m2c_prelude.h"

M2C_UNK FUN_002a0750();
extern M2C_UNK D_005AB610[];

s32 FUN_002a3f10(s32 **arg0, u8 *arg1)
{
  s32 temp_a0;
  u8 *temp_a1;
  temp_a1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_a0 = *((s32 *) (((s32 *) temp_a1) + 2));
  FUN_002a0750(temp_a0, *((s32 *) (((s8 *) ((temp_a0 * 0x6) + ((&(*D_005AB610)) + ((*(*arg0)) * 0x3C)))) + 0x14)), *((s32 *) (((s8 *) temp_a1) + 4)), *((s32 *) (((s8 *) temp_a1) + 0)));
  return 1;
}

