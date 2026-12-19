#include "m2c_prelude.h"

extern M2C_UNK D_002EA0C0[];
extern u8 *D_00470570;
extern u8 *D_00470958;

void FUN_002ea0f0(void)
{
  u8 *new_var;
  s8 *new_var2;
  new_var = D_00470570;
  new_var2 = (s8 *) D_00470958;
  *((s8 *) (((s8 *) new_var) + 0x8AB2)) = 1;
  if (new_var && new_var)
  {
  }
  *((s8 *) (((s8 *) new_var) + 0x8AB3)) = -1;
  *((s32 *) (((s8 *) new_var) + 0x891C)) = 0;
  *((M2C_UNK **) (new_var2 + 0x24)) = &(*D_002EA0C0);
}

